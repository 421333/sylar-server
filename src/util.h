#pragma once 

#include <string>
#include <cstdint>
#include "log.h"

namespace wcong
{

    std::string LogEventToString(wcong::LogLevel level);
 
    uint32_t getThreadId();
    
    uint32_t getFiberId();

}