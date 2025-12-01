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
// #include <util.h>  避免头文件重复包含问题 但是 宏 需要使用util中的方法，所以使用前置声明，到链接的时候会解决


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

    /*
        LogFormatter 日志格式化器
        1.m_patter用来定义格式化的模式串
        2.m_items用来存储格式化后的日志，是一个vector，存储的是LogFormatterItem的智能指针，每个LogFormatterItem的format()方法用于格式化日志的一部分
        3.m_format_items是一个unordered_map，存储的是格式化指令和对应的lambda函数，用于根据格式化指令生成对应的LogFormatterItem
        4.init()用来解析模式串: 状态机+策略模式+工厂模式
        5.format()用来格式化日志，遍历m_items，调用对应的LogFormatterItem的format()方法，将格式化后的日志拼接成一个字符串返回
    */ 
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

    /*
        LogAppender 日志输出器
        1.具有输出器级别的level和formatter，具有默认值
        2.log()方法，纯虚函数，用于派生类继承重写，真正的日志输出，在派生类中实现，因为不同的输出器有不同的输出逻辑
          同时日志输出之前，需要再次进行appender级别的日志过滤，并使用formatter格式化日志，所以需要level和formatter成员变量
    */ 
    class LogAppender{
    public:
        using ptr = std::shared_ptr<LogAppender>;
        
        LogAppender(LogFormatter::ptr formatter = nullptr, LogLevel level = LogLevel::DEBUG);
        
        virtual void log(std::shared_ptr<Logger> logger, wcong::LogEvent::ptr event) = 0;
        
        void setFormatter(LogFormatter::ptr formatter){m_formatter = formatter;}
        LogFormatter::ptr getFormatter() const {return m_formatter;}
        void setLevel(LogLevel level){m_level = level;}
        LogLevel getLevel() const {return m_level;}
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


    /*
        Logger 日志器
        1.有日志器级别的level和formatter，具有默认值
        2.可以添加多个appenders，每个appenders有自己的level和formatter
        3.如果appender没有设置level和formatter，则使用Logger的level和formatter，
          如果appender设置了level和formatter，则使用appender的level和formatter
        4.name用于区别不用的Logger
        5.log()方法，用于Logger级别的日志过滤，同时遍历appenders，调用appenders的log()方法，真正的log()在appender中
        6.继承std::enable_shared_from_this<Logger>，用于在log()方法中使用shared_from_this()
          shared_from_this()返回的是一个指向自身的share_ptr，这个share_ptr是当前对象的share_ptr，所以不会出现double free的问题。
    */ 
    class Logger : public std::enable_shared_from_this<Logger>
    {
    public:
        using ptr = std::shared_ptr<Logger>;

        Logger(const std::string &name = "root",
               LogLevel level = LogLevel::DEBUG,
               LogFormatter::ptr formatter = nullptr);

        void log(const wcong::LogEvent::ptr event);

        std::string getName() const { return m_name; }
        void setName(const std::string &name) { m_name = name; }

        LogFormatter::ptr getFormatter() const { return m_formatter; }
        void setFormatter(LogFormatter::ptr formatter) { m_formatter = formatter; }

        LogLevel getLevel() const {return m_level;}
        void setLevel(LogLevel level) {m_level = level;}

        void addAppender(wcong::LogAppender::ptr appender);
        void delAppender(wcong::LogAppender::ptr appender);
        std::vector<wcong::LogAppender::ptr> getAllAppenders();
    private:
        std::string m_name;
        std::vector<wcong::LogAppender::ptr> m_appenders;
        LogLevel m_level;
        LogFormatter::ptr m_formatter;
    };

    /*

    */
    class LogEventWrap{
    public:
        LogEventWrap(Logger::ptr logger, LogEvent::ptr event);
        ~LogEventWrap();

        std::stringstream& getSs();
    private:
        Logger::ptr m_logger;
        LogEvent::ptr m_event;
    }; 

}

// 专门进行的前置声明，用来给宏使用，因为引入util.h会导致循环include,所以采用前置声明，单独放到一个namespace做区分
namespace wcong {

    uint32_t getThreadId();
    
    uint32_t getFiberId();
}

// 日志宏放在命名空间外，供直接使用
#define WCONG_LOG_LEVEL(logger, level)                                                   \
    if ((logger)->getLevel() <= (level))                                                \
        wcong::LogEventWrap(                                                            \
            (logger),                                                                   \
            std::make_shared<wcong::LogEvent>(                                         \
                time(0), (level), 0, wcong::getThreadId(), wcong::getFiberId(),        \
                __FILE__, __LINE__))                                                   \
            .getSs()

#define WCONG_LOG_INFO(logger) \
    WCONG_LOG_LEVEL(logger, wcong::LogLevel::INFO)

#define WCONG_LOG_DEBUG(logger) \
    WCONG_LOG_LEVEL(logger, wcong::LogLevel::DEBUG)

#define WCONG_LOG_WARN(logger) \
    WCONG_LOG_LEVEL(logger, wcong::LogLevel::WARN)

#define WCONG_LOG_ERROR(logger) \
    WCONG_LOG_LEVEL(logger, wcong::LogLevel::ERROR)

#define WCONG_LOG_FATAL(logger) \
    WCONG_LOG_LEVEL(logger, wcong::LogLevel::FATAL)

