#include "virtual_drive.hpp"
#include <iostream>
#include <vector>

int main() {
    VirtualDrive drive(10); 
    std::cout << "Drive status: " << static_cast<int>(drive.GetStatus()) << std::endl;
    std::cout << drive.GetSmartData() << std::endl;
    std::vector<uint8_t> sector(SECTOR_SIZE, 0xAB);
    drive.WriteSector(1, sector);
    auto data = drive.ReadSector(1);
    std::cout << "Sector 1 data (first 8 bytes): ";
    for (size_t i = 0; i < 8 && i < data.size(); ++i) {
        std::cout << std::hex << static_cast<int>(data[i]) << " ";
    }
    std::cout << std::endl;
    std::cout << drive.GetSmartData() << std::endl;
    return 0;
}