//
//  MSELogger.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/17/24.
//

#include "MSELogger.h"


/* static */ const String MSELogger::ERROR = "ERROR";
/* static */ const String MSELogger::FINEST = "FINEST";
/* static */ const String MSELogger::FINE = "FINE";
/* static */ const String MSELogger::INFO = "INFO";

/* static */ MSERootLogger* MSERootLogger::m_instance = nullptr;

/* static */ MSERootLogger* MSERootLogger::getInstance() {
    if(m_instance == nullptr){
        m_instance = new MSERootLogger();
    }
    return m_instance;
}

void MSERootLogger::logUnconditionally(const String& level, const String& message) {
    Time now = Time::getCurrentTime();
    String formatted = "[" + now.toISO8601(true) + "][" + level + "] " + message;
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
        log(INFO, message);
    }
}

void MSELogger::fine(const String & message) {
    if (isFineEnabled()) {
        log(FINE, message);
    }
}
void MSELogger::finest(const String & message) {
    if (isFinestEnabled()) {
        log(FINEST, message);
    }
}

void MSELogger::error(const String & message) {
    if (isErrorEnabled()) {
        log(ERROR, message);
    }
}

inline bool MSELogger::isErrorEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return currentLevel == LogLevel::ERROR ||
           currentLevel == LogLevel::FINE ||
           currentLevel == LogLevel::FINEST ||
           currentLevel == LogLevel::INFO;
}

inline bool MSELogger::isInfoEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return currentLevel == LogLevel::INFO ||
           currentLevel == LogLevel::FINE ||
           currentLevel == LogLevel::FINEST;

}

inline bool MSELogger::isFineEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return currentLevel == LogLevel::FINE ||
           currentLevel == LogLevel::FINEST;
}

inline bool MSELogger::isFinestEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return  currentLevel == LogLevel::FINEST;
}

inline LogLevel MSELogger::getCurrentLogLevel() const {
    if(m_logLevelOverride.has_value()) {
        return m_logLevelOverride.value();
    }
    return MSERootLogger::getInstance()->getDefaultLogLevel();
}

void MSELogger::setLogLevel(LogLevel level) {
    this->m_logLevelOverride = level;
}

void MSELogger::log(const String& level, const String& message) {
    String updatedMessage = m_prefix + ":" + message;
    MSERootLogger::getInstance()->logUnconditionally(level, updatedMessage);
}
