//
//  MSELogger.cpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/17/24.
//

#include "MSELogger.h"
#include "../utils/Utilities.h"

/* static */ const String MSELogger::ERROR = "ERROR";
/* static */ const String MSELogger::FINEST = "FINEST";
/* static */ const String MSELogger::FINE = "FINE";
/* static */ const String MSELogger::INFO = "INFO";

/* static */ std::weak_ptr<MSERootLogger> MSERootLogger::m_instance;

/* static */ std::atomic_ullong MSERootLogger::m_sequenceNumber = 0;
 

/* statuc */ std::shared_ptr<MSERootLogger> MSERootLogger::getInstance() {
   
    static std::mutex mutex;
    static bool hasInstance;
    
       while (true) {
           std::scoped_lock lk(mutex);

           std::shared_ptr<MSERootLogger> shared = m_instance.lock();
           if (shared) {
               return shared;
           }
           if (hasInstance) {
               // allow deleters to make progress and try again
               continue;
           }

           hasInstance = true;
           shared.reset(new MSERootLogger(), [](MSERootLogger* ptr){
               std::scoped_lock lk2(mutex);
               delete ptr;
               hasInstance = false;
           });
           m_instance = shared;
           return shared;
       }
}

void MSERootLogger::logUnconditionally(const String& level, const String& message) {
    Time now = Time::getCurrentTime();
    juce::Thread* thr = juce::Thread::getCurrentThread();
    String threadName = thr == nullptr ? "Unknown" : thr->getThreadName();
    std::thread::id threadId = std::this_thread::get_id();
    String thrId = mse::int_to_hex(juce::Thread::getCurrentThreadId());
    unsigned long long seqNumber = m_sequenceNumber.fetch_add(1);
    String formatted = "[" + now.toISO8601(true) + "][" + String(seqNumber) + "][Thread " + thrId + ":" + threadName+ "][" + level + "] " + message;
    m_logger.logMessage(formatted);
}

MSERootLogger::MSERootLogger() :
    logFile("/tmp/muse-sounds.log"),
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
    m_prefix(prefix),
    m_rootLogger(MSERootLogger::getInstance()) {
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

bool MSELogger::isErrorEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return currentLevel == LogLevel::ERROR ||
           currentLevel == LogLevel::FINE ||
           currentLevel == LogLevel::FINEST ||
           currentLevel == LogLevel::INFO;
}

bool MSELogger::isInfoEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return currentLevel == LogLevel::INFO ||
           currentLevel == LogLevel::FINE ||
           currentLevel == LogLevel::FINEST;

}

bool MSELogger::isFineEnabled() const {
    LogLevel currentLevel = getCurrentLogLevel();
    return currentLevel == LogLevel::FINE ||
           currentLevel == LogLevel::FINEST;
}

bool MSELogger::isFinestEnabled() const {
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
    m_rootLogger->logUnconditionally(level, updatedMessage);
}
