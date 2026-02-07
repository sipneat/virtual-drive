#include <cstdint>
#include <map>
#include <vector>
#include <string>
#include <mutex>
#include <thread>
#include <atomic>
#include <condition_variable>
#include <ostream>

const uint32_t SECTOR_SIZE = 512;

struct SmartData
{
  float currentTemp;
  uint64_t powerOnHours;
  uint64_t totalBytesWritten;
  uint64_t totalBytesRead;
  uint64_t totalValidBytesRead;
};

class VirtualDrive
{
private:
  const uint64_t capacity;
  const uint64_t maxLBA;
  std::map<uint64_t, std::vector<uint8_t>> storage;
  uint8_t status;
  SmartData smartData;
  std::mutex driveMutex;
  std::atomic<bool> running{true};
  std::condition_variable cv;
  std::mutex cvMutex;
  std::thread physicsThread;

  void MonitorSystem();

public:
  VirtualDrive(uint64_t capacityInGB);
  ~VirtualDrive();
  void WriteSector(uint64_t lba, const std::vector<uint8_t> &data);
  std::vector<uint8_t> ReadSector(uint64_t lba);
  uint8_t GetStatus() { return status; }
  SmartData GetSmartData() { return smartData; }
};

std::ostream &operator<<(std::ostream &os, const SmartData &data);