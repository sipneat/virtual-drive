#include "virtual_drive.hpp"
#include <vector>
#include <cstring>

// Windows DLL export
#ifdef _WIN32
  #define DRIVE_API __declspec(dllexport)
#else
  #define DRIVE_API
#endif

extern "C" {
  DRIVE_API VirtualDrive *Drive_Create(uint64_t capacityInGB)
  {
    return new VirtualDrive(capacityInGB);
  }

  DRIVE_API void Drive_Destroy(VirtualDrive *drive)
  {
    if (drive)
      delete drive;
  }

  DRIVE_API void Drive_Write(VirtualDrive *drive, uint64_t lba, const uint8_t *data, size_t len)
  {
    if (!drive || !data)
      return;

    std::vector<uint8_t> buf(data, data + len);
    drive->WriteSector(lba, buf);
  }

  DRIVE_API void Drive_Read(VirtualDrive *drive, uint64_t lba, uint8_t *buffer, size_t bufferLen)
  {
    if (!drive || !buffer)
      return;

    std::vector<uint8_t> data = drive->ReadSector(lba);

    size_t copySize;
    if (data.size() < bufferLen)
      copySize = data.size();
    else
      copySize = bufferLen;

    std::memcpy(buffer, data.data(), copySize);
  }

  DRIVE_API uint8_t Drive_GetStatus(VirtualDrive *drive)
  {
    if (!drive)
      return 0;
    return drive->GetStatus();
  }

  DRIVE_API float Drive_GetTemperature(VirtualDrive *drive)
  {
    if (!drive)
      return 0.0f;
    return drive->GetSmartData().currentTemp;
  }

  DRIVE_API uint64_t Drive_GetPowerOnHours(VirtualDrive *drive)
  {
    if (!drive)
      return 0;
    return drive->GetSmartData().powerOnHours;
  }

  DRIVE_API uint64_t Drive_GetTotalBytesWritten(VirtualDrive *drive)
  {
    if (!drive)
      return 0;
    return drive->GetSmartData().totalBytesWritten;
  }

  DRIVE_API uint64_t Drive_GetTotalBytesRead(VirtualDrive *drive)
  {
    if (!drive)
      return 0;
    return drive->GetSmartData().totalBytesRead;
  }

  DRIVE_API uint64_t Drive_GetTotalValidBytesRead(VirtualDrive *drive)
  {
    if (!drive)
      return 0;
    return drive->GetSmartData().totalValidBytesRead;
  }
}