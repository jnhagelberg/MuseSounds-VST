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

class MSERootLogger {
public:
    
    static MSERootLogger* getInstance();
    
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
    
    //Singleton constructor
    MSERootLogger();
    ~MSERootLogger();
    LogLevel m_defaultLogLevel = LogLevel::FINE;
    File logFile;
    juce::FileLogger m_logger;
    static MSERootLogger* m_instance;
    
};

class MSELogger {
public:
    MSELogger(const String & prefix);
    MSELogger(const String & prefix, LogLevel level);
    void info(const String & message);
    void fine(const String & message);
    void finest(const String & message);
    void error(const String & message);
    inline bool isInfoEnabled() const;
    inline bool isErrorEnabled() const;
    inline bool isFinestEnabled() const;
    inline bool isFineEnabled() const;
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

};




#endif /* MSELogger_h */
