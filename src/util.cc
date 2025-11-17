#include "util.h"

namespace wcong
{
    std::string toString(wcong::LogLevel level)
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

}
