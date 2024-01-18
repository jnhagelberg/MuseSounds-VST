//
//  MSELogger.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/17/24.
//

#include "MSELogger.h"


/* static */ MSERootLogger* MSERootLogger::m_instance = nullptr;

/* static */ MSERootLogger* MSERootLogger::getInstance() {
    if(m_instance == nullptr){
        m_instance = new MSERootLogger();
    }
    return m_instance;
}

void MSERootLogger::logUnconditionally(const String& message) {
    Time now = Time::getCurrentTime();
    String formatted = "[" + now.toISO8601(true) + "] " + message;
    m_logger.logMessage(formatted);
}

MSERootLogger::MSERootLogger() :
    logFile("/tmp/muses-sounds.log"),
    m_logger(logFile,"") {
}

MSERootLogger::~MSERootLogger()  {
    
}

void MSERootLogger::setDefaultLogLevel(LogLevel defaultLevel) {
    m_defaultLogLevel = defaultLevel;
}

LogLevel MSERootLogger::getDefaultLogLevel() const {
    return m_defaultLogLevel;
}

MSELogger::MSELogger(const String & prefix, LogLevel level) :
    m_prefix(prefix) {
        m_logLevelOverride = level;
}

MSELogger::MSELogger(const String & prefix) :
    m_prefix(prefix) {

}
void MSELogger::info(const String & message) {
    if (isInfoEnabled()) {
        log(message);
    }
}

void MSELogger::fine(const String & message) {
    if (isFineEnabled()) {
        log(message);
    }
}
void MSELogger::finest(const String & message) {
    if (isFinestEnabled()) {
        log(message);
    }
}

void MSELogger::error(const String & message) {
    if (isErrorEnabled()) {
        log(message);
    }
}

inline bool MSELogger::isErrorEnabled() const {
    LogLevel level = getLogLevel();
    return level == LogLevel::ERROR;
}

inline bool MSELogger::isInfoEnabled() const {
    LogLevel level = getLogLevel();
    return level == LogLevel::ERROR || 
           level == LogLevel::INFO;
}

inline bool MSELogger::isFineEnabled() const {
    LogLevel level = getLogLevel();
    return level == LogLevel::FINE ||
           level == LogLevel::ERROR ||
           level == LogLevel::INFO;
}

inline bool MSELogger::isFinestEnabled() const {
    LogLevel level = getLogLevel();
    return  level == LogLevel::FINEST ||
            level == LogLevel::FINE ||
            level == LogLevel::ERROR ||
            level == LogLevel::INFO;
}
inline LogLevel MSELogger::getLogLevel() const {
    if(m_logLevelOverride.has_value()) {
        return m_logLevelOverride.value();
    }
    return MSERootLogger::getInstance()->getDefaultLogLevel();
}

void MSELogger::setLogLevel(LogLevel level) {
    this->m_logLevelOverride = level;
}

void MSELogger::log(const String& message) {
    String updatedMessage = m_prefix + ":" + message;
    MSERootLogger::getInstance()->logUnconditionally(updatedMessage);
}
