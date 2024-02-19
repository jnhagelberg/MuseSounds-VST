//
//  MSELogger.hpp
//  MUSE_SOUNDS_EXPLORER
//
//  Created by Jeff Hagelberg on 1/17/24.
//

#ifndef MSELogger_h
#define MSELogger_h

#include <JuceHeader.h>

enum LogLevel {
    FINEST,
    FINE,
    INFO,
    ERROR,
    OFF /* no messages */
};

/**
 * Root logger.  This class ia a thread-safe weak singleton.  The singleton instance
 * is automatically deleted when there are no loggers that reference it. 
 */
class MSERootLogger {
public:
    //for now
    MSERootLogger();
    ~MSERootLogger();
    static std::shared_ptr<MSERootLogger> getInstance();

    void setDefaultLogLevel(LogLevel defaultLevel);

    LogLevel getDefaultLogLevel() const;
    
   /*
    * Singletons should not be cloneable.
    */
    MSERootLogger(MSERootLogger &other) = delete;
   
   /**
    * Singletons should not be assignable.
    */
    void operator=(const MSERootLogger &) = delete;

    void logUnconditionally(const String &level, const String& message);
private:

    LogLevel m_defaultLogLevel = LogLevel::FINE;
    File logFile;
    juce::FileLogger m_logger;
    
    //weak singleton
    static std::weak_ptr<MSERootLogger> m_instance;
    static std::atomic_ullong m_sequenceNumber;
    
};

class MSELogger {
public:
    MSELogger(const String & prefix);
    MSELogger(const String & prefix, LogLevel level);
    void info(const String & message);
    void fine(const String & message);
    void finest(const String & message);
    void error(const String & message);
    bool isInfoEnabled() const;
    bool isErrorEnabled() const;
    bool isFinestEnabled() const;
    bool isFineEnabled() const;
    inline LogLevel getCurrentLogLevel() const;
    void setLogLevel(LogLevel level);
private:
    std::optional<LogLevel> m_logLevelOverride;
    const String m_prefix;
    void log(const String& level, const String& message);
    static const String ERROR;
    static const String FINEST;
    static const String FINE;
    static const String INFO;
    std::shared_ptr<MSERootLogger> m_rootLogger;

};




#endif /* MSELogger_h */
