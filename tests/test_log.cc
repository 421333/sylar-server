#include "log.h"


int main(){
    
    // std::cout << formatter.format(nullptr, event);
    
    // wcong::Logger::ptr logger = std::make_shared<wcong::Logger>();
    
    // 初级版测试
    /*
    wcong::Logger::ptr logger(new wcong::Logger());
    
    wcong::LogFormatter::ptr formatter(new wcong::LogFormatter("%d{%Y-%m-%d %H:%M:%S}%T%t%T%F%T[%p]%T[%c]%T<%f:%l>%T%m%n"));
    logger->setFormatter(formatter);
    
    wcong::FileLogAppernder::ptr fileAppender = std::make_shared<wcong::FileLogAppernder>("/home/wcong/code/cpp_code/practice/wcong/bin/log/test.log");

    wcong::LogFormatter::ptr fileFormatter(new wcong::LogFormatter("%d{%Y-%m-%d %H:%M:%S}%T<%f:%l>%T%m%n"));
    fileAppender->setFormatter(fileFormatter);
    fileAppender->setLevel(wcong::LogLevel::WARN);
    logger->addAppender(fileAppender);
    
    wcong::StdoutAppernder::ptr stdAppender = std::make_shared<wcong::StdoutAppernder>();
    
    wcong::LogFormatter::ptr stdFormatter(new wcong::LogFormatter("%d{%Y-%m-%d %H:%M:%S}%T[%p]%T[%c]%T<%f:%l>%T%m%n"));
    stdAppender->setFormatter(stdFormatter);
    stdAppender->setLevel(wcong::LogLevel::INFO);
    logger->addAppender(stdAppender);

    wcong::LogEvent::ptr event(new wcong::LogEvent(time(0),wcong::LogLevel::DEBUG , 0, 1, 2,__FILE__, __LINE__));
    event->getSs() << "this is a debug log msg";
    logger->log(logger, event);
    
    event.reset(new wcong::LogEvent(time(0),wcong::LogLevel::INFO , 0, 1, 2,__FILE__, __LINE__));
    event->getSs() << "this is a info log msg";
    logger->log(logger, event);
    
    event.reset(new wcong::LogEvent(time(0),wcong::LogLevel::WARN , 0, 1, 2,__FILE__, __LINE__));
    event->getSs() << "this is a warn log msg";
    logger->log(logger, event);

    event.reset(new wcong::LogEvent(time(0),wcong::LogLevel::ERROR , 0, 1, 2,__FILE__, __LINE__));
    event->getSs() << "this is a error log msg";
    logger->log(logger, event);

    event.reset(new wcong::LogEvent(time(0),wcong::LogLevel::FATAL , 0, 1, 2,__FILE__, __LINE__));
    event->getSs() << "this is a fatal log msg";
    logger->log(logger, event);
    */

    // 高级版测试
    wcong::Logger::ptr logger(new wcong::Logger());
    wcong::StdoutAppernder::ptr stdAppender = std::make_shared<wcong::StdoutAppernder>();
    // wcong::LogFormatter::ptr stdFormatter(new wcong::LogFormatter("%d{%Y-%m-%d %H:%M:%S}%T[%p]%T[%c]%T<%f:%l>%T%m%n"));
    // stdAppender->setFormatter(stdFormatter);
    // stdAppender->setLevel(wcong::LogLevel::INFO);
    logger->addAppender(stdAppender);

    WCONG_LOG_INFO(logger) << "this is a log msg , level info";

    
    return 0;
}