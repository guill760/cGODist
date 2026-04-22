#include "CGO_headers.h"
std::string ConfigurationLoader::findValueForKey(const std::string &Key) {
    if (m_configVec.empty()) {
        LogNotify("Start Loading configuration",LogLevel::Info);
        LoadConfiguration();
    } else {
        LogNotify("Configuration already loaded",LogLevel::Info);
    }

    for (const std::pair<std::string,std::string>& p :  m_configVec) {
        if (Key==p.first) {
            LogNotify("Key "+p.first+"="+p.second+" Found",LogLevel::Debug);
            return p.second;
        }
    }
    LogNotify("Key "+Key+" not found",LogLevel::Warning);
    return "";
}
ConfigurationLoader::ConfigurationLoader(std::string filepath):m_filepath(std::move(filepath)) {

}
void ConfigurationLoader::LoadConfiguration() {
    std::ifstream strConfigfile(m_filepath);
    /*Attention Limit = 400*/
    char line[400];
    if (strConfigfile.is_open()) {
        while (strConfigfile.getline(line, 400)) {
            std::string tmpStr = line;
            const size_t start=tmpStr.find("=");
            if (start!=std::string::npos) {
                std::string value = tmpStr.substr(start+1, std::string::npos - 1);
                std::string key = tmpStr.substr(0, start);
                std::string CharToRemove="\"";
                size_t removePos1=value.find(CharToRemove);
                if (removePos1!=std::string::npos) {
                    value=value.erase(removePos1,1);
                }
                size_t removePos2=value.find(CharToRemove);
                if (removePos2!=std::string::npos){
                    value=value.erase(removePos2,1);
                }
                m_configVec.emplace_back(key, value);
            }
        }
    }else {
        LogNotify("Problem encountered during configuration file loading ",LogLevel::Error);
        throw std::runtime_error("Problem encountered during configuration file loading");
    }
    strConfigfile.close();

    if (m_configVec.empty()) {
        LogNotify("no Configuration found in file in "+m_filepath,LogLevel::Warning );
    }else {
        LogNotify("Loading Configuration File succeeded ",LogLevel::Info );
    }
}

void ConfigurationLoader::Attach(LoggerObsPtr observerPtr) {
    m_logger=observerPtr;
}
void ConfigurationLoader::LogNotify(const std::string& msg,const LogLevel& level)  {
    m_logger->Update(msg,level);
}
