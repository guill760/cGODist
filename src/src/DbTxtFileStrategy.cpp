#include "CGO_headers.h"


DbTxtFileStrategy::DbTxtFileStrategy(const std::string& fn):IDBCity()  {
    dbfilename=fn;
};

void DbTxtFileStrategy::Attach(const LoggerObsPtr observer) {
    m_logObserver=observer;
}

Location DbTxtFileStrategy::findCity (std::string name, std::string countryCode) {
    LogNotify("Je loggue depuis findCity",LogLevel::Info);
    Location loc{};
    char c;
    std::ifstream dbfile(dbfilename);
    int countRes=0;
    std::string line;
    if (!dbfile.is_open()) {
        //logger.log(Logger::LogLevel::Error,"Cannot open DB file "+dbfilename);
        return loc;
    }
    while (std::getline(dbfile, line)) {
        std::istringstream input(line);
        std::string field,tmp;
        std::array<std::string,12> fields;

        int i=0;
        bool lineOk=false;
        while (std::getline(input, field, '\t')) {
            if ((field==name && i==2)) {
                countRes++;
                lineOk=true;
            }
            if (lineOk) {
                std::istringstream input2(line);

                // restart from the beginning of fields to extract all the wanted fields
                for (int j=0;std::getline(input2, tmp, '\t');j++) {
                    fields[j]=tmp;
                }
                if (fields[0]==countryCode) {
                    loc.country_code=fields[0];
                    loc.postal_code=fields[1];
                    loc.city_name=fields[2];
                    loc.country_name=fields[0];
                    loc.latitude=atof(fields[9].c_str());
                    loc.longitude=atof(fields[10].c_str());
                    dbfile.close();
                    return loc;
                } else {
                    continue;
                }
            }
            i++;
        }
    }
    std::cout<<"DBG - End Of file"<<std::endl;
    dbfile.close();
    return loc;
}
std::vector<Location> DbTxtFileStrategy::findLocationByName (std::string name) {
    std::vector<Location> locs{};
    LogNotify("try to get log instance",LogLevel::Debug);
    const LoggerObsPtr logger=Logger::getInstance(LogLevel::Info);
    LogNotify("Entering in find Location by Name",LogLevel::Debug);
    std::string line;
    std::ifstream dbfile(dbfilename);
    int countRes=0;
    int itemFoundIdx=-1;
    LogNotify("Check if Db File is open",LogLevel::Debug);
    if (!dbfile.is_open()) {
        LogNotify("DbFile is not open ",LogLevel::Debug);
        logger->Update("Cannot open DB file "+dbfilename,LogLevel::Error);

        return locs;
    }
    LogNotify("Db File is open",LogLevel::Debug);

    while (std::getline(dbfile, line)) {
        //LogNotify("Get line loop",LogLevel::Debug);
        std::istringstream input(line);
        std::string field,tmp;
        std::vector<std::string> fields;
        int i=0;
        bool lineOk=false;
        //dbfile.clear();
        try {
            while (std::getline(input, field, '\t')) {

                if ((field==name && i==2)) {
                    //LogNotify("Entering in found city block",LogLevel::Debug);
                    countRes++;
                    lineOk=true;
                    itemFoundIdx++;
                }
                if (lineOk) {
                    //LogNotify("Split string",LogLevel::Debug);
                    fields=splitString(line, '\t');
                    //LogNotify("End Split string : len="+int2str(fields.size()),LogLevel::Debug);

                    Location loc;
                    loc.country_code=fields[0];
                    loc.postal_code=fields[1];
                    loc.city_name=fields[2];
                    loc.country_name=fields[0];
                    loc.latitude=atof(fields[9].c_str());
                    loc.longitude=atof(fields[10].c_str());
                    if (locs.size()>0 && (locs[locs.size()-1].latitude!=loc.latitude || locs[locs.size()-1].longitude!=loc.longitude)) {
                        locs.emplace_back(loc);
                    }else {
                        if (locs.size()==0) {
                            locs.emplace_back(loc);
                        }
                    }
                }
                i++;
                //dbfile.clear();
            }
        }catch (std::exception &e) {
            std::cout<<e.what()<<std::endl;
        }
    }
    dbfile.close();
    return locs;
}
void DbTxtFileStrategy::LogNotify(const std::string& msg, const LogLevel& level=LogLevel::Info) {
    m_logObserver->Update(msg,level);
}




/*Utils*/

