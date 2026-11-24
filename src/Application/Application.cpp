#include "Application.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <map>

const int FONT_HEIGHT = 20;
#ifdef ARDUINO
#define printString print
#include <GxEPD2_BW.h>
#endif

bool Application::shouldUpdateMlb() {
    time_t currentTime = time(NULL);
    struct tm* timeinfo = localtime(&currentTime);
    if(_lastMlbRunTime != 0) {
        if (timeinfo->tm_hour < 7) {
            return false;
        }

        if (difftime(currentTime, _lastMlbRunTime) < 60 * 60 * 4) {
            return false; // Skip if last update was less than 4 hours ago
        }
    }
    return true;
}

bool Application::shouldUpdateNhl() {
    time_t currentTime = time(NULL);
    struct tm* timeinfo = localtime(&currentTime);
    if(_lastNhlRunTime != 0) {
        if (difftime(currentTime, _lastNhlRunTime) < 60 * 60 * 1) {
            return false; // Skip if last update was less than 24 hours ago
        }
    }
    return true;
}

bool Application::shouldUpdateMarket() {
    time_t currentTime = time(NULL);
    struct tm* timeinfo = localtime(&currentTime);
    if(_lastStockInfoRunTime != 0) {
        
        if (difftime(currentTime, _lastStockInfoRunTime) < 60 * 60 *4) {
            return false; // Skip if last update was less than 90 minutes ago
        }
    
        if (timeinfo->tm_wday == 0 || timeinfo->tm_wday == 6) {
            return false; // Skip weekends
        }

        if (timeinfo->tm_hour < 9 || (timeinfo->tm_hour == 9 && timeinfo->tm_min < 30) ||
            timeinfo->tm_hour > 17) {
            return false;
        }
    }
    return true;
}

bool Application::shouldUpdateBlynk() {
    time_t currentTime = time(NULL);
    if(_lastBlynkRunTime != 0) {
        if (difftime(currentTime, _lastBlynkRunTime) < 60 * 15) {
            return false; // Skip if last update was less than 15 minutes ago
        }
    }
    return true;
}

bool Application::shouldUpdateGoogle() {
    time_t currentTime = time(NULL);
    if(_lastGoogleTaskRunTime != 0) {
        if (difftime(currentTime, _lastGoogleTaskRunTime) < 60 * 10) {
            return false; // Skip if last update was less than 10 minutes ago
        }
    }
    return true;
}

void Application::getGoogleInfo(std::pair<std::vector<GoogleScriptApi::Task>, std::vector<GoogleScriptApi::StockInfo> >& googleInfo)
{
    GoogleScriptApi api(_secrets.getGoogleTasksUrl());
    googleInfo = api.getTasksAndStocks(_retriever);
}

void Application::getMarketInfo(std::vector<MarketApi::EquityInfo>& equities)
{
    // Symbol to Name map
    std::map<std::string, std::string> symbolsToNames;
    for(const auto& stock : _stocksToRetrieve) {
        symbolsToNames[stock.ticker] = stock.displayName;
    }
    MarketApi marketApi(_secrets.getMarketApiKey());
    marketApi.getEquityInfo(symbolsToNames, _retriever, equities);
}

void Application::getMlbInfo(std::vector<MlbApi::TeamStanding>& alEastStandings, std::vector<MlbApi::WildCardStanding>& wildCardStandings)
{
    MlbApi api(_secrets.getMlbStandingsUrl());
    api.getStandings(_retriever, alEastStandings, wildCardStandings);
}

void Application::getNhlInfo(std::map<std::string, std::vector<NhlApi::TeamStanding> >& leagueStandings)
{
    NhlApi api(_secrets.getNhlStandingsUrl());
    api.getStandings(_retriever, leagueStandings);
}

std::string Application::getBlynkValue()
{
    BlynkApi blynkApi(_secrets.getBlynkAuthToken());
    return blynkApi.getVirtualPinValue(_retriever);
}

void Application::getGoogleCalendarEvents(std::vector<GoogleScriptApi::Event>& events)
{
    GoogleScriptApi api("");
    api.getCalendarEvents(_retriever, _secrets.getGoogleCalendarUrl(), events);
}