LogLevel:
enum INFO, DEBUG,WARN, ERROR, FATAL

LogEvent:
uint32_t time,
enum level,
uint32_t elapse,
uint32_t thread_id,
uint32_t fiber_id,
char* file,
uint32_t line,
stringstream ss,    // return ss.str();



LogFormatter:
format(): LogEvent->string
init(): pattern ->  vec -> for in vec -> 策略模式，根据item实例化对应的LogFormatterItem并调用对应的format()
level


LogFormatterItem:
                 LogFormatterItem
                    (format)
                        |
MessageFormatItem  TimeFormatItem  LevelFormatItem ...
unordered_map<string, function> map



LogAppender:
            LogAppender
              log()
                |
            ---------
            |       |
StdoutLogAppender   FileLogAppender
（log: cout）        (log: ofstream)
LogFormatter



Logger:
LogFormatter
vector<LogAppender>
level
name


LogManager:


