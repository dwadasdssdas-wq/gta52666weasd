#pragma once
#include "includes.h"

namespace RAGEDriver {
    class DriverInterface {
    private:
        HANDLE device_handle;
        bool initialized;
        
    public:
        DriverInterface();
        ~DriverInterface();
        
        bool initialize();
        void shutdown();
        
        template<typename T>
        T read(uintptr_t address);
        
        template<typename T>
        bool write(uintptr_t address, T value);
        
        bool read_buffer(uintptr_t address, void* buffer, size_t size);
        bool write_buffer(uintptr_t address, void* buffer, size_t size);
        
        uintptr_t get_base_address();
        uintptr_t get_peb();
        
        bool is_initialized() const { return initialized; }
    };
    
    extern std::unique_ptr<DriverInterface> driver;
}