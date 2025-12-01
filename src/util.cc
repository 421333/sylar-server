#include "util.h"
#include <cstdint>
#include <unistd.h>
#include <sys/syscall.h>

namespace wcong
{
    std::string LogEventToString(wcong::LogLevel level)
    {
        {
            switch (level)
            {
#define XX(name)         \
    case LogLevel::name: \
        return #name;

                XX(DEBUG);
                XX(INFO);
                XX(WARN);
                XX(ERROR);
                XX(FATAL);
            default:
                return "UNKNOWN";
#undef XX
            }
        }
    }

    uint32_t getThreadId(){
        return syscall(SYS_gettid);
    }

    uint32_t getFiberId(){
        return 0;
    }

}
