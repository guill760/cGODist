#include "CGO_headers.h"
int main() {
    system("CLS");
    system("chcp 65001");
    const LoggerObsPtr logger=Logger::getInstance(LogLevel::Debug);
    ConfigurationLoader loader("../conf/CGO.conf");

    loader.Attach(logger);
    std::string value=loader.findValueForKey("DBFilePath");
    std::unique_ptr<IDBCity> dbContext=std::make_unique<DbTxtFileStrategy>(value);
    DbTxtFileStrategy dbCitiesTextFile(value);
    dbCitiesTextFile.Attach(logger);

    //logger->Update("test log",LogLevel::Info);
    std::string strFrom;
    std::string strTo;
    strFrom=userSpecialInput("From : ");
    strTo=userSpecialInput("To   :");

    auto start = std::chrono::high_resolution_clock::now();
    logger->Update("Searching for start location",LogLevel::Info);
    std::vector<Location> foundLocsFrom=dbCitiesTextFile.findLocationByName(strFrom);
    logger->Update("Searching for destination location",LogLevel::Info);
    std::vector<Location> foundLocsTo=dbCitiesTextFile.findLocationByName(strTo);

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> float_ms = end - start;

    std::ostringstream oss;
    oss<<float_ms.count()/1000;
    std::string chronoStr=oss.str();
    logger->Update("Retrieving start & destinations coords in DB took "+chronoStr+"  sec",LogLevel::Info);

    int idxA=0, fromIdx=0;
    int idxB=0, toIdx=0;

    if (foundLocsFrom.size()>1 || foundLocsTo.size()>1) {
        logger->Update("Too many results : Please, specify origin and/or destination location among following locations",LogLevel::Info);
    }
    logger->Update("Start locations found :"+int2str(foundLocsFrom.size()),LogLevel::Info);
    logger->Update("Destination locations found :"+int2str(foundLocsTo.size()),LogLevel::Info);
    if (foundLocsFrom.size()>1 || foundLocsTo.size()>1) {
        logger->Update("Press any key ..",LogLevel::Input);
        char c;
        c=_getch();
    }
    if (!foundLocsFrom.empty() && !foundLocsTo.empty()){
        logger->Update("Some results were found",LogLevel::Info);
        if (foundLocsFrom.size()>1) {
            for (const Location& locA : foundLocsFrom) {
                displayOneLineIdxList(locA,idxA);
                idxA++;
            }
            fromIdx=str2int(userStdInput("Type Corresponding index of start location :"));

        }
        if (foundLocsTo.size()>1) {
            for (const Location& locB : foundLocsTo) {
                displayOneLineIdxList(locB,idxB);
                idxB++;
            }
            toIdx=str2int(userStdInput("Type Corresponding index of destination location :"));
        }

        Location from=foundLocsFrom[fromIdx];
        Location to=foundLocsTo[toIdx];
        calculateDisplayDistanceLineResult(from,to);
    }
    else {
        logger->Update("No dest or depart FOUND",LogLevel::Warning);
    }
    logger->Update("END OF Main App",LogLevel::Info);
    system(CHCP_RESTORE_CODE);
}