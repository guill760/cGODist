#include "CGO_headers.h"

std::vector<std::string> splitString(const std::string &str, char delimiter){
    std::vector<std::string> tokens;
    std::string token;
    std::stringstream ss(str);

    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token); // Keep empty tokens if delimiter repeats
    }
    return tokens;
}

void displayHeaderAlert(const std::string& alertMsg) {
    std::cout<<"!!! La saisie convertie en utf8 automatiquement :ne pas tenir compte des caractères transcodés visuellement !!!"
             <<std::endl<<std::endl;
}
std::string double_to_string(const double num) {
    std::ostringstream oss;
    // Force fixed-point notation and high precision
    oss << std::fixed << std::setprecision(15) << num;
    std::string s = oss.str();

    // Remove trailing zeros
    s.erase(s.find_last_not_of('0') + 1, std::string::npos);
    // Remove decimal point if no fractional part remains
    if (!s.empty() && s.back() == '.') {
        s.pop_back();
    }
    return s;
}

std::string int2str(const unsigned long long num) {
    std::ostringstream oss;
    oss<<num;
    return oss.str();
}
int str2int(const std::string& in) {
    int out;
    std::istringstream iss(in);
    iss>>out;
    return out;
}

std::string locationToString(const Location& loc) {
    std::ostringstream oss;
    oss<<loc.city_name<<"|"<<loc.country_code<<"|"<<loc.latitude<<"|"<<loc.longitude<<"|"<<loc.postal_code;
    return oss.str();
}

void displayLocation(const Location& loc) {
    std::cout<<" City = "<<loc.city_name<<std::endl;
    std::cout<<" Country = "<<loc.country_code<<std::endl;
    std::cout<<" Postal Code = "<<loc.postal_code<<std::endl;
    std::cout<<" Lat = "<<loc.latitude<<std::endl;
    std::cout<<" Lng = "<<loc.longitude<<std::endl;
    std::cout<<std::endl;
}

void displayOneLineIdxList(const Location& locA, const int id) {
    const LoggerObsPtr logger=Logger::getInstance(LogLevel::Info);
    std::ostringstream oss;
    oss<<id<<" [ CITY="<<locA.city_name<<", POSTAL_CODE="<<locA.postal_code<<", COUNTRY CODE ="<<locA.country_code<<", GPS= ("<<locA.latitude<<","<<locA.longitude<<") ]";
    logger->Update(oss.str(),LogLevel::Output);
}
long double dist(const Location& A, const Location& B) {
    return R * acos(sin((A.latitude/180)*M_PI)
        *sin((B.latitude/180)*M_PI) + cos((A.latitude/180)*M_PI)
        *cos((B.latitude/180)*M_PI) * cos(((B.longitude - A.longitude)/180)*M_PI));
}
void calculateDisplayDistanceLineResult(const Location& locA, const Location& locB) {
    const LoggerObsPtr logger=Logger::getInstance(LogLevel::Info);
    logger->Update("",LogLevel::Output);
    logger->Update("*******************************************RESULT*******************************************",LogLevel::Output);
    logger->Update("Flight Distance:",LogLevel::Output);
    logger->Update("********************************************************************************************",LogLevel::Output);
    std::ostringstream oss;
    oss<<"FROM [ CITY="<<locA.city_name<<", COUNTRY_CODE="<<locA.country_code<<", POSTAL_CODE="
    <<locA.postal_code<<", GPS=("<<locA.latitude<<","<<locA.longitude<<") ]";
    logger->Update(oss.str(),LogLevel::Output);
    oss.str("");
    oss<<"TO   [ CITY="<<locB.city_name<<", COUNTRY_CODE="<<locB.country_code <<", POSTAL_CODE="
    <<locB.postal_code<<", GPS=("<<locB.latitude<<","<<locB.longitude<<") ]";
    logger->Update(oss.str(),LogLevel::Output);
    oss.str("");
    oss<<"Result Distance = "<<dist(locA,locB)<< " km";
    logger->Update(oss.str(),LogLevel::Output);
    logger->Update("********************************************************************************************",LogLevel::Output);
    logger->Update("",LogLevel::Output);
}
std::string userSpecialInput(const std::string& quest)
{
    const LoggerObsPtr logger=Logger::getInstance(LogLevel::Debug);
    std::ostringstream oss;
    std::string word;
    logger->Update(quest,LogLevel::Input);

    char c=_getch();
    while (c!='\r' && c!='\n') {
        if (c==8) {
            _putch(c);
            word.erase(word.length()-1);
            c=_getch();
        }
        else {
                word.push_back(c);
                _putch(c);
                c=_getch();
        }
    }
    _putch('\n');
    oss<<"(User Input="<<word<<")";
    logger->Update(oss.str(),LogLevel::Input);
    return word;
}

void testChar() {
    int ch=_getch();
    while (ch!='\r' && ch!='\n') {
        std::cout<<ch<<std::endl;
        _putch(ch);
        ch = _getch();
    }
}

std::string userStdInput(const std::string& quest) {
    const LoggerObsPtr logger=Logger::getInstance(LogLevel::Debug);

    std::string resp;
    logger->Update(quest,LogLevel::Input);
    std::cin>>resp;
    return resp;
}

void displayTitle() {

    std::cout<<"--------------------------------------------------------------------------------"<<std::endl;
    std::cout<<"               Compute flight distance from city A to city B on Earth              "<<std::endl;
    std::cout<<"--------------------------------------------------------------------------------"<<std::endl;
}