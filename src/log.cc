#include "log.h"
#include "util.h"
#include <stdexcept>
#include <utility>

namespace wcong
{

    LogEvent::LogEvent(uint32_t time, LogLevel level, uint32_t elapse, uint32_t thread_id,
                       uint32_t fiber_id, const char *file, uint32_t line)
        : m_time(time), m_level(level), m_elapse(elapse), m_threadId(thread_id), m_fiberId(fiber_id), m_filename(file), m_line(line)
    {
    }

    class DateTimeFormatterItem : public LogFormatterItem
    {
    public:
        DateTimeFormatterItem(const std::string &fmt = "") : m_format( fmt.empty() ? "%Y-%m-%d %H:%M:%S" : fmt) {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            time_t now = event->getTime();
            struct tm tm;
            localtime_r(&now, &tm);
            char buff[80];
            strftime(buff, sizeof(buff), m_format.c_str(), &tm);
            os << buff;
        }

    private:
        std::string m_format;
    };

    class LevelFormatterItem : public LogFormatterItem
    {
    public:
        LevelFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << wcong::LogEventToString(event->getLevel());
        }
    };

    class ElapseFormatterItem : public LogFormatterItem
    {
    public:
        ElapseFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << event->getElapse();
        }
    };

    class ThreadIdFormatterItem : public LogFormatterItem
    {
    public:
        ThreadIdFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << event->getThreadId();
        }
    };

    class FiberIdFormatterItem : public LogFormatterItem
    {
    public:
        FiberIdFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << event->getFiberId();
        }
    };

    class FilenameFormatterItem : public LogFormatterItem
    {
    public:
        FilenameFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << event->getFilename();
        }
    };

    class LineFormatterItem : public LogFormatterItem
    {
    public:
        LineFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << event->getLine();
        }
    };

    class NewlineFormatterItem : public LogFormatterItem
    {
    public:
        NewlineFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << "\n";
        }
    };

    class TabFormatterItem : public LogFormatterItem
    {
    public:
        TabFormatterItem(const std::string &fmt = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << "\t";
        }
    };

    class StringFormatterItem : public LogFormatterItem
    {
    public:
        StringFormatterItem(const std::string &str = "") : m_string(str) {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << m_string;
        }

    private:
        std::string m_string;
    };

    class MessageFormatterItem : public LogFormatterItem
    {
    public:
        MessageFormatterItem(const std::string &str = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            os << event->getContent();
        }
    };

    class LoggerNameFormatterItem : public LogFormatterItem
    {
    public:
        LoggerNameFormatterItem(const std::string &str = "") {}
        void formatItem(Logger::ptr logger, std::ostream &os, LogEvent::ptr event) override
        {
            // os << "temp" ;
            os << logger->getName();
        }
    };

    LogFormatter::LogFormatter(std::string pattern)
        : m_pattern(pattern)
    {

#define XX(str, C) \
    m_format_items[#str] = [](const std::string &fmt) { return LogFormatterItem::ptr(new C(fmt)); }

        XX(d, DateTimeFormatterItem);
        XX(m, MessageFormatterItem);
        XX(p, LevelFormatterItem);
        XX(r, ElapseFormatterItem);
        XX(c, LoggerNameFormatterItem);
        XX(t, ThreadIdFormatterItem);
        XX(n, NewlineFormatterItem);
        XX(f, FilenameFormatterItem);
        XX(l, LineFormatterItem);
        XX(T, TabFormatterItem);
        XX(F, FiberIdFormatterItem);

#undef XX
        init();
    }

    std::string LogFormatter::format(std::shared_ptr<Logger> logger, LogEvent::ptr event)
    {
        std::stringstream ss;
        for (auto &item : m_items)
        {
            item->formatItem(logger, ss, event);
        }
        return ss.str();
    }

    void LogFormatter::init()
    {
        // str, format, type
        /*
        std::tuple 中的三个元素分别代表：
        std::string (主字符串): 如果是格式化指令，这里存指令字符（如 "d", "m"）；如果是普通字符串，这里存字符串本身。
        std::string (子格式): 只对带 {} 的格式化指令有效，存储 {} 内部的内容（如 "H:M"）。
        int (类型): 0 代表普通字符串，1 代表格式化指令。
        */
        std::vector<std::tuple<std::string, std::string, int>> vec;
        std::string nstr;

        // 核心循环 (for 循环遍历 m_pattern)
        for (size_t i = 0; i < m_pattern.size(); ++i)
        {
            if (m_pattern[i] != '%') // 遇到普通字符：如果当前字符不是 %，就把它追加到一个临时字符串 nstr 中。
            {
                nstr.append(1, m_pattern[i]);
                continue;
            }
            if ((i + 1) < m_pattern.size() && m_pattern[i + 1] == '%') // 遇到 %%：这是一个转义，表示想输出一个真正的 %。把它追加到 nstr 中，并跳过下一个 %。
            {
                nstr.append(1, '%');
                i++;
                continue;
            }

            size_t n = i + 1;
            int fmt_status = 0; // fmt_status: 这是状态机的核心，它有三种状态  0:初始状态   1:读到了{，正在解析子格式  2:读到了}，子格式解析完成
            std::string str;    // 用来存储格式化指令的字符（比如 "d", "p", "m"）。
            std::string fmt;    // 用来存储子格式字符串（比如 "Y-m-d"）
            size_t fmt_begin = 0;

            while (n < m_pattern.size())
            {
                char ch = m_pattern[n];
                if (fmt_status == 0)
                {
                    // 在未进入大括号时，只接受字母或大括号开始/结束
                    if (!(isalpha((unsigned char)ch) || ch == '{' || ch == '}'))
                    {
                        break;
                    }
                    if (ch == '{')
                    {
                        str = m_pattern.substr(i + 1, n - i - 1);
                        fmt_status = 1;
                        n++;
                        fmt_begin = n;
                        continue;
                    }
                }
                else if (fmt_status == 1)
                {
                    // 进入大括号后，接受任意字符直到遇到匹配的 '}'
                    if (ch == '}')
                    {
                        fmt = m_pattern.substr(fmt_begin, n - fmt_begin);
                        fmt_status = 2;
                        break;
                    }
                    // 继续读取大括号内的任意字符
                    n++;
                    continue;
                }
                n++;
            }

            if (fmt_status == 0)
            {
                if (!nstr.empty())
                {
                    vec.push_back(std::make_tuple(nstr, "", 0));
                    nstr.clear();
                }
                str = m_pattern.substr(i + 1, n - i - 1);
                vec.push_back(std::make_tuple(str, fmt, 1));
                i = n > 0 ? n - 1 : 0;
            }
            else if (fmt_status == 1)
            {
                std::cout << "<<Error: pattern parse failed: " << m_pattern << " - " << m_pattern.substr(i) << ">>" << std::endl;
                vec.push_back(std::make_tuple("Error: pattern parse failed", fmt, 0));
            }
            else if (fmt_status == 2)
            {
                if (!nstr.empty())
                {
                    vec.push_back(std::make_tuple(nstr, "", 0));
                    nstr.clear();
                }
                vec.push_back(std::make_tuple(str, fmt, 1));
                // 已经读取到 '}'，将 i 设为 n，这样 for 循环的 ++i 会跳过 '}'
                i = n;
            }
        }

        if (!nstr.empty())
        {
            vec.push_back(std::make_tuple(nstr, "", 0));
        }

        /*
        举例：对于 "%d{%H:%M} %m%n"，经过第一阶段，vec 中的内容会是：
        [
            { "d", "H:M", 1 },       // %d{%H:%M}
            { " ", "", 0 },           // 空格
            { "m", "", 1 },            // %m
            { "n", "", 1 }             // %n
        ]
        其中每个元素是一个三元组 (str, format, type)，type 为 0 表示普通字符串，1 表示格式化指令
        之后，init 函数会遍历 vec，根据 type 决定创建哪种 FormatterItem 对象，并将其存入 m_items。
        这样，LogFormatter 就拥有了一系列具体的 FormatterItem 对象，能够根据日志事件动态生成格式化后的日志字符串。
        这就是典型的“策略模式”应用：不同的 FormatterItem 类实现了相同的接口（FormatterItem），但有不同的行为（format 方法），LogFormatter 通过组合这些策略对象，实现了灵活的日志格式化功能。
        */

        for (auto &item : vec)
        {
            // 检查类型：取出元组中的类型 int
            if (std::get<2>(item) == 0) // 如果是普通字符串 (类型 0)
            {
                // 直接创建一个 StringFormatItem 对象，并将字符串本身作为构造参数传进去
                m_items.push_back(LogFormatterItem::ptr(new StringFormatterItem(std::get<0>(item))));
            }
            else // 如果是格式化指令 (类型 1)
            {
                auto it = m_format_items.find(std::get<0>(item)); // 从元组中取出指令字符串（如 "d"）,用这个字符串作为键，去 s_format_items 工厂 map 中查找对应的lambda函数
                if (it == m_format_items.end())
                {
                    // 比如模板里写了个非法的 %z）：为了程序的健壮性，它会创建一个特殊的 StringFormatItem 来显示错误信息。
                    m_items.push_back(LogFormatterItem::ptr(new StringFormatterItem("<<error format %" + std::get<0>(item) + ">>")));
                }
                else
                {
                    // 取出对应的 lambda 函数，并将元组中的子格式字符串（如 "H:M"）作为参数调用这个 lambda。lambda 函数会返回一个新创建的 DateTimeFormatItem 对象的智能指针。
                    m_items.push_back(it->second(std::get<1>(item)));
                }
            }
        }
    }


    LogAppender::LogAppender(LogFormatter::ptr formatter, LogLevel level)
        : m_formatter(std::move(formatter)), m_level(level)
    {
    }


    FileLogAppernder::FileLogAppernder(std::string filepath)
        : m_filepath(std::move(filepath))
    {
        reopen();
    }

    void FileLogAppernder::log(std::shared_ptr<Logger> logger, wcong::LogEvent::ptr event)
    {
        if(event->getLevel() < m_level) return;
        if(!m_ofs.is_open()){
            reopen();
            if(!m_ofs.is_open()){
                std::cerr << "failed to open log file: " << m_filepath << std::endl;
                return;
            }
        }
        m_ofs << m_formatter->format(logger, event);
        m_ofs.flush();
    }

    void FileLogAppernder::reopen()
    {
        if(m_ofs.is_open()){
            m_ofs.close();
        }
        m_ofs.clear();
        m_ofs.open(m_filepath, std::ios::out | std::ios::app);
    }

    void StdoutAppernder::log(std::shared_ptr<Logger> logger, wcong::LogEvent::ptr event)
    {
        if(event->getLevel() < m_level) return;
        // std::cout << event->getContent();
        std::cout << m_formatter->format(logger,event);
        std::cout.flush();
    }

    Logger::Logger(const std::string &name, LogLevel level, LogFormatter::ptr formatter)
        : m_name(name),
          m_level(level),
          m_formatter(formatter ? formatter : LogFormatter::ptr(new LogFormatter("%d{%Y-%m-%d %H:%M:%S}%T%t%T%F%T[%p]%T[%c]%T<%f:%l>%T%m%n")))
    {
    }

    void Logger::log(wcong::LogEvent::ptr event)
    {
        for(auto& appender : m_appenders){
            if(event->getLevel() < m_level) continue;
            appender->log(shared_from_this(), event);
        }
    }

    void Logger::addAppender(wcong::LogAppender::ptr appender)
    {
        if (!appender->getFormatter())
        {
            // 如果 Appender 没有自己的格式化器，则使用 Logger 的默认格式化器
            appender->setFormatter(m_formatter);
        }
        m_appenders.push_back(appender);
    }

    void Logger::delAppender(wcong::LogAppender::ptr appender)
    {
        auto it = m_appenders.begin();
        while(it != m_appenders.end()){
            if(*it == appender){
                it = m_appenders.erase(it);
            }else{
                it++;
            }
        }
    }

    std::vector<wcong::LogAppender::ptr> Logger::getAllAppenders()
    {
        return m_appenders;
    }


    LogEventWrap::LogEventWrap(Logger::ptr logger, LogEvent::ptr event)
        :m_logger(std::move(logger)), m_event(std::move(event))
    {
        if(!m_logger){
            throw std::invalid_argument("LogEventWrap requires a non-null logger");
        }
    }


    LogEventWrap::~LogEventWrap(){
        if(m_logger && m_event){
            m_logger->log(m_event);
        }       
    }

    std::stringstream& LogEventWrap::getSs(){
        return m_event->getSs();
    }
}
