
#ifndef LOGGER_CGO_HEADERS_H
#define LOGGER_CGO_HEADERS_H
#include <string>
#include <array>
#include <iostream>
#include <sstream>
#include <memory>
#include <utility>
#include <vector>
#include <fstream>
#include <conio.h>
#include <cctype>
#include <chrono>
#include <cmath>
#include <iomanip>

#include <ios>
#ifndef M_PI
#define M_PI 3.14159265358979
#endif
#define R 6371 //Rayon moyen de la sphère (cas de la terre)
#define CHCP_RESTORE_CODE "chcp 850"

typedef struct Location {
    std::string city_name;
    std::string postal_code;
    std::string country_code;
    std::string country_name;
    double latitude;
    double longitude;
} Location;

enum class LogLevel {
    Error=0,
    Warning,
    Output,
    Input,
    Info,
    Debug
};

class ILoggerObserver {
public:
    virtual ~ILoggerObserver(){};
    virtual void Update(const std::string &msg,LogLevel level ) = 0;
};
using LoggerObsPtr=std::shared_ptr<ILoggerObserver>;

class ILoggingSubject {
public:
    virtual ~ILoggingSubject(){};
    virtual void Attach(LoggerObsPtr observerPtr ) = 0;
    virtual void LogNotify(const std::string& msg,const LogLevel& level) = 0;
};

class IDBCity
{
public:
    virtual ~IDBCity() =default;
    virtual Location findCity(std::string name,std::string countryCode) = 0;
    virtual std::vector<Location> findLocationByName(std::string name) = 0;
};


class ConfigurationLoader:public ILoggingSubject  {
public:
    explicit ConfigurationLoader(std::string filepath);

    [[nodiscard]] std::string findValueForKey(const std::string &Key);
    void Attach(LoggerObsPtr observerPtr ) override;
    void LogNotify(const std::string& msg,const LogLevel& level) override;

private:
    void LoadConfiguration();
    const std::string m_filepath;
    LoggerObsPtr m_logger;

    std::vector<std::pair<std::string,std::string>> m_configVec;
};
class Logger;
using InstancePtr=std::shared_ptr<Logger>;

class Logger : public  ILoggerObserver{
public:

    ~Logger() override;

    void Update(const std::string& msg, LogLevel level ) override;
    void log(LogLevel logLevel, const std::string& message) const;
    void setLogLevel(LogLevel logLevel);
    static InstancePtr getInstance(LogLevel logLevel);

protected:
    static InstancePtr instance;
    Logger(LogLevel level);
    //ILoggingSubject& m_subject;
    LogLevel m_logLevel{LogLevel::Error} ;
    struct MakeSharedEnabler ;
};

class DbTxtFileStrategy : public IDBCity,ILoggingSubject {
private:
    std::string dbfilename;
    LoggerObsPtr m_logObserver;

public:
    explicit DbTxtFileStrategy(const std::string& fn) ;
    Location findCity (std::string name, std::string countryCode) override;
    std::vector<Location> findLocationByName (std::string name) override;
    void Attach(LoggerObsPtr observer) override;
    void LogNotify(const std::string& msg, const LogLevel& level) override;
};

/*
 * Utils
 */
std::vector<std::string> splitString(const std::string &str, char delimiter);
void displayHeaderAlert(const std::string& alertMsg);
std::string double_to_string(const double num);
std::string int2str(const unsigned long long num);
int str2int(const std::string& in);
std::string locationToString(const Location& loc);
void displayLocation(const Location& loc);
void displayOneLineIdxList(const Location& locA, const int id);
long double dist(const Location& A, const Location& B) ;
void calculateDisplayDistanceLineResult(const Location& locA, const Location& locB);
std::string userSpecialInput(const std::string& quest);
std::string userStdInput(const std::string& quest);
void displayTitle();
#endif //LOGGER_CGO_HEADERS_H
