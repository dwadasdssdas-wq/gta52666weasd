#include "driver.h"

namespace RAGEDriver {
    std::unique_ptr<DriverInterface> driver;
    
    DriverInterface::DriverInterface() : device_handle(INVALID_HANDLE_VALUE), initialized(false) {}
    
    DriverInterface::~DriverInterface() {
        shutdown();
    }
    
    bool DriverInterface::initialize() {
        device_handle = CreateFileA("\\\\.\\RAGEDriver", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (device_handle == INVALID_HANDLE_VALUE) {
            return false;
        }
        
        initialized = true;
        return true;
    }
    
    void DriverInterface::shutdown() {
        if (device_handle != INVALID_HANDLE_VALUE) {
            CloseHandle(device_handle);
            device_handle = INVALID_HANDLE_VALUE;
        }
        initialized = false;
    }
    
    template<typename T>
    T DriverInterface::read(uintptr_t address) {
        T value;
        if (read_buffer(address, &value, sizeof(T))) {
            return value;
        }
        return T();
    }
    
    template<typename T>
    bool DriverInterface::write(uintptr_t address, T value) {
        return write_buffer(address, &value, sizeof(T));
    }
    
    bool DriverInterface::read_buffer(uintptr_t address, void* buffer, size_t size) {
        if (!initialized) return false;
        
        DRIVER_READ_REQUEST request;
        request.address = address;
        request.size = size;
        request.buffer = (uintptr_t)buffer;
        
        DWORD bytes_returned;
        return DeviceIoControl(device_handle, IOCTL_READ_MEMORY, &request, sizeof(request), &request, sizeof(request), &bytes_returned, NULL);
    }
    
    bool DriverInterface::write_buffer(uintptr_t address, void* buffer, size_t size) {
        if (!initialized) return false;
        
        DRIVER_WRITE_REQUEST request;
        request.address = address;
        request.size = size;
        request.buffer = (uintptr_t)buffer;
        
        DWORD bytes_returned;
        return DeviceIoControl(device_handle, IOCTL_WRITE_MEMORY, &request, sizeof(request), &request, sizeof(request), &bytes_returned, NULL);
    }
    
    uintptr_t DriverInterface::get_base_address() {
        if (!initialized) return 0;
        
        DRIVER_BASE_REQUEST request;
        DWORD bytes_returned;
        
        if (DeviceIoControl(device_handle, IOCTL_GET_BASE, &request, sizeof(request), &request, sizeof(request), &bytes_returned, NULL)) {
            return request.base_address;
        }
        
        return 0;
    }
    
    uintptr_t DriverInterface::get_peb() {
        if (!initialized) return 0;
        
        DRIVER_PEB_REQUEST request;
        DWORD bytes_returned;
        
        if (DeviceIoControl(device_handle, IOCTL_GET_PEB, &request, sizeof(request), &request, sizeof(request), &bytes_returned, NULL)) {
            return request.peb_address;
        }
        
        return 0;
    }
    
    // Явные инстанциации шаблонов
    template int DriverInterface::read<int>(uintptr_t);
    template float DriverInterface::read<float>(uintptr_t);
    template uintptr_t DriverInterface::read<uintptr_t>(uintptr_t);
    template Vector3 DriverInterface::read<Vector3>(uintptr_t);
    
    template bool DriverInterface::write<int>(uintptr_t, int);
    template bool DriverInterface::write<float>(uintptr_t, float);
    template bool DriverInterface::write<uintptr_t>(uintptr_t, uintptr_t);
    template bool DriverInterface::write<Vector3>(uintptr_t, Vector3);
}