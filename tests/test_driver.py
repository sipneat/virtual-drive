import time
import random
from virtual_drive import VirtualDrive

SECTOR_SIZE = 512

def test_printout(drive, duration):
    print("-" * 40)
    print(f"test complete in {duration:.2f} seconds")
    print(f"    final status: {drive.get_status()}")
    print(f"    final temperature: {drive.get_temperature():.2f} C")
    print(f"    total power-on hours: {drive.get_power_on_hours()}")
    print(f"    total bytes written: {drive.get_total_bytes_written()}")
    print(f"    total bytes read: {drive.get_total_bytes_read()}")
    print(f"    total valid bytes read: {drive.get_total_valid_bytes_read()}")

def test_read_write():
    print("testing write/read functionality...")

    DRIVE_SIZE_GB = 1

    with VirtualDrive(DRIVE_SIZE_GB) as drive:
        start_time = time.time()
        for _ in range(10):
            lba = random.randint(0, 100)
            data_to_write = bytes([random.randint(0, 255) for _ in range(SECTOR_SIZE)])
            drive.write(lba, data_to_write)
            data_read = drive.read(lba, SECTOR_SIZE)
            if data_to_write != data_read:
                print('*' * 40)
                print(f"    data mismatch at LBA {lba}")
                print(f"    written: {data_to_write.hex()}")
                print(f"    read   : {data_read.hex()}")
        end_time = time.time()
        test_printout(drive, end_time - start_time)

def test_physics():
    print("testing physics...")

    DRIVE_SIZE_GB = 1

    with VirtualDrive(DRIVE_SIZE_GB) as drive:
        start_time = time.time()
        time.sleep(5)
        end_time = time.time()
        test_printout(drive, end_time - start_time)

if __name__ == "__main__":
    test_physics()
    test_read_write()
        
