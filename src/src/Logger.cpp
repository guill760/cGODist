#include "CGO_headers.h"
InstancePtr Logger::instance=nullptr;
struct Logger::MakeSharedEnabler : public Logger {
    MakeSharedEnabler(const LogLevel logLevel) : Logger(logLevel) {
    }
};

void Logger::Update(const std::string& msg, const LogLevel level ) {
    log(level,msg);
}

Logger::Logger(const LogLevel level):m_logLevel(level) {
}
Logger::~Logger() {
    log(LogLevel::Info,"Logger is destroyed");
}
void Logger::log(const LogLevel logLevel, const std::string &message) const {
    auto logLevelStr=[](const LogLevel& lvl) {
        switch (lvl) {
            case LogLevel::Error:
                return "ERROR  ";
            case LogLevel::Warning:
                return "WARNING";
            case LogLevel::Info:
                return "INFO   ";
            case LogLevel::Debug:
                return "DEBUG  ";
            case LogLevel::Output:
                return "OUTPUT ";
            case LogLevel::Input:
                return "INPUT  ";
            default:
                return "UNKNOWN";
        }
    };
    if (logLevel > m_logLevel) {
        return;
    }
    std::clog <<"[ CGO-"<<logLevelStr(logLevel)<<"] - "<< message << std::endl;
}

InstancePtr Logger::getInstance(LogLevel logLevel) {
    if(instance==nullptr) {
        instance = std::make_shared<MakeSharedEnabler>(logLevel);
        instance->log(LogLevel::Info,"Logger is created");
    }
    return instance;
}

void Logger::setLogLevel(const LogLevel logLevel) {
    m_logLevel = logLevel;
}