import ctypes
import os
import sys

class VirtualDrive:
    def __init__(self, size_gb):
        """
        Initialize my C++ Virtual Drive
        
        :param self
        :param size_gb: Size of your drive in gigabytes
        """
        self.lib = self._load_library()

        self.lib.Drive_Create.argtypes = [ctypes.c_uint64]
        self.lib.Drive_Create.restype = ctypes.c_void_p

        self.lib.Drive_Destroy.argtypes = [ctypes.c_void_p]
        self.lib.Drive_Destroy.restype = None

        self.lib.Drive_Write.argtypes = [ctypes.c_void_p, ctypes.c_uint64, 
                                         ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t]
        self.lib.Drive_Write.restype = None
        
        self.lib.Drive_Read.argtypes = [ctypes.c_void_p, ctypes.c_uint64, 
                                        ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t]
        self.lib.Drive_Read.restype = None

        self.lib.Drive_GetStatus.argtypes = [ctypes.c_void_p]
        self.lib.Drive_GetStatus.restype = ctypes.c_uint8
        
        self.lib.Drive_GetTemperature.argtypes = [ctypes.c_void_p]
        self.lib.Drive_GetTemperature.restype = ctypes.c_float

        self.lib.Drive_GetPowerOnHours.argtypes = [ctypes.c_void_p]
        self.lib.Drive_GetPowerOnHours.restype = ctypes.c_uint64

        self.lib.Drive_GetTotalBytesWritten.argtypes = [ctypes.c_void_p]
        self.lib.Drive_GetTotalBytesWritten.restype = ctypes.c_uint64

        self.lib.Drive_GetTotalBytesRead.argtypes = [ctypes.c_void_p]
        self.lib.Drive_GetTotalBytesRead.restype = ctypes.c_uint64

        self.lib.Drive_GetTotalValidBytesRead.argtypes = [ctypes.c_void_p]
        self.lib.Drive_GetTotalValidBytesRead.restype = ctypes.c_uint64

        self.obj = self.lib.Drive_Create(size_gb)
        if not self.obj:
            raise RuntimeError("Failed to create VirtualDrive instance")

    def _load_library(self):
        """
        Locates and loads compiled shared library
        
        :param self
        """
        if os.name == 'nt':
            lib_name = "drive_sim.dll"
            paths = [
                os.path.join(os.path.dirname(__file__), '../build/bin/Release', lib_name),
                os.path.join(os.path.dirname(__file__), '../build/bin/Debug', lib_name),
                os.path.join(os.path.dirname(__file__), '../build/bin', lib_name)
            ]
        else:
            lib_name = 'libdrive_sim.so'
            paths = [
                os.path.join(os.path.dirname(__file__), '../build', lib_name)
            ]
        
        for path in paths:
            if os.path.exists(path):
                try:
                    return ctypes.CDLL(path)
                except OSError as e:
                    print(f"Found library at {path} but failed to load: {e}")
        
        raise FileNotFoundError(f"Could not find {lib_name}. Did you compile with CMake?")
    
    def close(self):
        """
        Clean up C++ memory
        
        :param self
        """
        if self.obj:
            self.lib.Drive_Destroy(self.obj)
            self.obj = None

    def __enter__(self):
        return self
    
    def __exit__(self, exc_type, exc_val, exc_tb):
        self.close()

    def write(self, lba, data: bytes):
        """
        Write bytes to the specific LBA
        
        :param self
        :param lba: Logical Block Address to write to
        :param data: Data to write (must be SECTOR_SIZE (512) bytes)
        :type data: bytes
        """
        if not isinstance(data, (bytes, bytearray)):
            raise TypeError("Data must be bytes")
    
        c_data = (ctypes.c_uint8 * len(data)).from_buffer_copy(data)

        self.lib.Drive_Write(self.obj, lba, c_data, len(data))

    def read(self, lba, size=512) -> bytes:
        """
        Reads 'size' bytes from LBA
        
        :param self
        :param lba: Logical Block Address to read from
        :param size: Number of bytes to read (default 512)
        :return: Data read from the drive
        :rtype: bytes
        """
        buffer = (ctypes.c_uint8 * size)()
        self.lib.Drive_Read(self.obj, lba, buffer, size)
        return bytes(buffer)
    
    def get_status(self) -> int:
        """
        Get current drive status
        
        :param self
        :return: Current drive status (0=OK, 1=Warning, 2=Critical)
        :rtype: int
        """
        return self.lib.Drive_GetStatus(self.obj)
    
    def get_temperature(self) -> float:
        """
        Get current drive temperature in Celsius
        
        :param self
        :return: Current drive temperature
        :rtype: float
        """
        return self.lib.Drive_GetTemperature(self.obj)
    
    def get_power_on_hours(self) -> int:
        """
        Get total power-on hours
        
        :param self
        :return: Total power-on hours
        :rtype: int
        """
        return self.lib.Drive_GetPowerOnHours(self.obj)
    
    def get_total_bytes_written(self) -> int:
        """
        Get total bytes written to the drive
        
        :param self
        :return: Total bytes written
        :rtype: int
        """
        return self.lib.Drive_GetTotalBytesWritten(self.obj)
    
    def get_total_bytes_read(self) -> int:
        """
        Get total bytes read from the drive
        
        :param self
        :return: Total bytes read
        :rtype: int
        """
        return self.lib.Drive_GetTotalBytesRead(self.obj)
    
    def get_total_valid_bytes_read(self) -> int:
        """
        Get total valid bytes read from the drive
        
        :param self
        :return: Total valid bytes read
        :rtype: int
        """
        return self.lib.Drive_GetTotalValidBytesRead(self.obj)
