#include "virtual_drive.hpp"
#include <iostream>
#include <chrono>

namespace DriveStatus
{
  const uint8_t BUSY = 0x01;
  const uint8_t DRDY = 0x02;
  const uint8_t DWF = 0x04;
  const uint8_t DSC = 0x08;
};

VirtualDrive::VirtualDrive(uint64_t capacityInGB)
    : capacity(capacityInGB * 1024ULL * 1024ULL * 1024ULL),
      maxLBA(capacity / SECTOR_SIZE - 1),
      status(DriveStatus::DRDY)
{
  smartData.currentTemp = 25.0;
  smartData.powerOnHours = 0;
  smartData.totalBytesWritten = 0;
  smartData.totalBytesRead = 0;
  smartData.totalValidBytesRead = 0;
  running = true;
  physicsThread = std::thread(&VirtualDrive::MonitorSystem, this);
}

VirtualDrive::~VirtualDrive()
{
  running = false;
  cv.notify_one();
  if (physicsThread.joinable())
    physicsThread.join();
}

void VirtualDrive::WriteSector(uint64_t lba, const std::vector<uint8_t> &data)
{
  {
    std::lock_guard<std::mutex> lock(driveMutex);
    status |= DriveStatus::BUSY;
    status &= ~DriveStatus::DRDY;
    status &= ~DriveStatus::DSC;
  }

  std::this_thread::sleep_for(std::chrono::milliseconds(100));

  {
    std::lock_guard<std::mutex> lock(driveMutex);
    status |= DriveStatus::DSC;

    if (lba > maxLBA)
    {
      status |= DriveStatus::DWF;
      status &= ~DriveStatus::BUSY;
      status |= DriveStatus::DRDY;
      std::cerr << "[FIRMWARE ERROR] LBA " << lba << " is out of bounds!" << std::endl;
      return;
    }

    if (data.size() != SECTOR_SIZE)
    {
      status |= DriveStatus::DWF;
      status &= ~DriveStatus::BUSY;
      status |= DriveStatus::DRDY;
      std::cerr << "[FIRMWARE ERROR] Data size " << data.size() << " is not equal to sector size!" << std::endl;
      return;
    }

    storage[lba] = data;

    smartData.currentTemp += 0.5f;
    smartData.totalBytesWritten += data.size();

    status &= ~DriveStatus::BUSY;
    status |= DriveStatus::DRDY;
  }
}

std::vector<uint8_t> VirtualDrive::ReadSector(uint64_t lba)
{
  {
    std::lock_guard<std::mutex> lock(driveMutex);
    status |= DriveStatus::BUSY;
    status &= ~DriveStatus::DRDY;
    status &= ~DriveStatus::DSC;
  }

  std::this_thread::sleep_for(std::chrono::milliseconds(100));

  {
    std::lock_guard<std::mutex> lock(driveMutex);
    status |= DriveStatus::DSC;

    if (lba > maxLBA)
    {
      status |= DriveStatus::DWF;
      status &= ~DriveStatus::BUSY;
      status |= DriveStatus::DRDY;
      std::cerr << "[FIRMWARE ERROR] LBA " << lba << " is out of bounds!" << std::endl;
      return std::vector<uint8_t>(SECTOR_SIZE, 0xFF);
    }  
    std::vector<uint8_t> data(SECTOR_SIZE, 0);
    if (storage.find(lba) != storage.end())
    {
      data = storage[lba];
      smartData.totalValidBytesRead += data.size();
    }

    smartData.currentTemp += 0.1f;
    smartData.totalBytesRead += data.size();

    status &= ~DriveStatus::BUSY;
    status |= DriveStatus::DRDY;
    return data;
  }
}

void VirtualDrive::MonitorSystem()
{
  while (running)
  {
    std::unique_lock<std::mutex> lock(cvMutex);

    cv.wait_for(lock, std::chrono::milliseconds(100), [this]
                { return !running; });

    if (!running)
      break;

    {
      std::lock_guard<std::mutex> driveLock(driveMutex);
      if (smartData.currentTemp > 25.0f)
        smartData.currentTemp -= 0.1f;
      smartData.powerOnHours++;
    }
  }
}

std::ostream &operator<<(std::ostream &os, const SmartData &data)
{
  os << "Current Temperature: " << data.currentTemp << " C\n";
  os << "Power-On Hours: " << data.powerOnHours << " hours\n";
  os << "Total Bytes Written: " << data.totalBytesWritten << " bytes\n";
  os << "Total Bytes Read: " << data.totalBytesRead << " bytes\n";
  os << "Total Valid Bytes Read: " << data.totalValidBytesRead << " bytes\n";
  return os;
}
