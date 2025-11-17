#pragma once

#include <stdint.h>
#include <string>
#include <sstream>
#include <unordered_map>
#include <functional>
#include <vector>
#include <tuple>
#include <memory>
#include <iostream>
#include <fstream>

namespace wcong
{

    class Logger;

    enum class LogLevel
    {
        UNKNOWN = 0,
        DEBUG = 1,
        INFO = 2,
        WARN = 3,
        ERROR = 4,
        FATAL = 5
    };

    class LogEvent
    {
    public:
        using ptr = std::shared_ptr<LogEvent>;

        LogEvent(uint32_t time, LogLevel level, uint32_t elapse, uint32_t thread_id,
                 uint32_t fiber_id, const char *file, uint32_t line);

        // getter
        uint32_t getTime() const { return m_time; }
        LogLevel getLevel() const { return m_level; }
        uint32_t getElapse() const { return m_elapse; }
        uint32_t getThreadId() const { return m_threadId; }
        uint32_t getFiberId() const { return m_fiberId; }
        const char *getFilename() const { return m_filename; }
        uint32_t getLine() const { return m_line; }
        std::stringstream &getSs() { return m_ss; }
        std::string getContent() const { return m_ss.str(); }

    private:
        uint32_t m_time = 0;
        LogLevel m_level = LogLevel::DEBUG;
        uint32_t m_elapse = 0;
        uint32_t m_threadId = 0;
        uint32_t m_fiberId = 0;
        const char *m_filename = nullptr;
        uint32_t m_line = 0;
        std::stringstream m_ss;
    };

    class LogFormatterItem
    {
    public:
        using ptr = std::shared_ptr<LogFormatterItem>;
        // Logger::ptr还没有声明，在声明前不能直接使用，但是在cpp文件中可以随意使用，因为进入cpp前已经声明
        virtual void formatItem(std::shared_ptr<Logger> logger, std::ostream &os, LogEvent::ptr event) = 0;
    };

    class LogFormatter
    {
    public:
        using ptr = std::shared_ptr<LogFormatter>;

        LogFormatter(std::string pattern);
        std::string format(std::shared_ptr<Logger> logger, LogEvent::ptr event);

        const std::string& getPattern() const {return m_pattern;}

    private:
        void init();

    private:
        using FormatItemFunc = std::function<LogFormatterItem::ptr(const std::string &fmt)>;

        std::string m_pattern;
        std::vector<LogFormatterItem::ptr> m_items;
        std::unordered_map<std::string, FormatItemFunc> m_format_items;
    };

    class LogAppender{
    public:
        using ptr = std::shared_ptr<LogAppender>;
        
        LogAppender(LogFormatter::ptr formatter = nullptr, LogLevel level = LogLevel::DEBUG);
        
        virtual void log(std::shared_ptr<Logger> logger, wcong::LogEvent::ptr event) = 0;
        
        void setFormatter(LogFormatter::ptr formatter){m_formatter = formatter;}
        void setLevel(LogLevel level){m_level = level;}
    protected:
        LogFormatter::ptr m_formatter;
        LogLevel m_level;
    };


    class FileLogAppernder : public LogAppender{
    public:
        FileLogAppernder(std::string filepath);
        void log(std::shared_ptr<Logger> logger,const wcong::LogEvent::ptr event) override;
        void reopen();
    private:
        std::string m_filepath;
        std::ofstream m_ofs;
    };

    class StdoutAppernder : public LogAppender{
    public:
        void log(std::shared_ptr<Logger> logger,const wcong::LogEvent::ptr event) override;
    private:
    };


    class Logger : public std::enable_shared_from_this<Logger>
    {
    public:
        using ptr = std::shared_ptr<Logger>;

        Logger(const std::string &name = "root", const LogLevel& level = LogLevel::DEBUG);

        void log(Logger::ptr logger, const wcong::LogEvent::ptr event);

        std::string getName() const { return m_name; }
        void setName(const std::string &name) { m_name = name; }

        LogFormatter::ptr getFormatter() const { return m_formatter; }
        void setFormatter(LogFormatter::ptr formatter) { m_formatter = formatter; }

        void addAppender(wcong::LogAppender::ptr appender);
        void delAppender(wcong::LogAppender::ptr appender);
        std::vector<wcong::LogAppender::ptr> getAllAppenders();
    private:
        std::string m_name;
        LogFormatter::ptr m_formatter;
        std::vector<wcong::LogAppender::ptr> m_appenders;
        LogLevel m_level;
    };

}
