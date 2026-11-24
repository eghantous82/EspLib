#include <gmock/gmock.h>
#include <map>
#include <string>
#include <vector>

#include "Api/GoogleScriptApi.h"
#include "Api/MarketApi.h"
#include "Api/MlbApi.h"
#include "Api/NhlApi.h"

using ::testing::Return;

class MockDataRetriever : public IDataRetriever {
public:
    MOCK_METHOD(std::string, getSportsData, (const std::string& url), (override));
    MOCK_METHOD(std::string, getStockInfo, (const std::string& url, const std::string& apiKey), (override));
    MOCK_METHOD(std::string, getGoogleTasks, (const std::string& url), (override));
    MOCK_METHOD(std::string, getGoogleCalendarEvents, (const std::string& url), (override));
    MOCK_METHOD(std::string, getBlynkValue, (const std::string& url), (override));
    MOCK_METHOD(void, logToGoogle, (const std::string& message), (override));
};

TEST(GoogleScriptApiTests, ParsesTasksAndStocksFromRetrieverResponse) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getGoogleTasks("tasks-url"))
        .WillOnce(Return(R"({"tasks":[{"tasks":[{"title":"Pay rent","status":"needsAction","due":"2026-12-01"}]}],"stocks":[{"ticker":"MSFT","displayName":"Microsoft"}]})"));

    GoogleScriptApi api("tasks-url");
    const auto result = api.getTasksAndStocks(retriever);

    ASSERT_EQ(1u, result.first.size());
    EXPECT_EQ("Pay rent", result.first[0].title);
    EXPECT_EQ("needsAction", result.first[0].status);
    EXPECT_EQ("2026-12-01", result.first[0].due);
    ASSERT_EQ(1u, result.second.size());
    EXPECT_EQ("MSFT", result.second[0].ticker);
    EXPECT_EQ("Microsoft", result.second[0].displayName);
}

TEST(GoogleScriptApiTests, ReturnsErrorItemsWhenTasksResponseIsEmpty) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getGoogleTasks("tasks-url")).WillOnce(Return(""));

    GoogleScriptApi api("tasks-url");
    const auto result = api.getTasksAndStocks(retriever);

    ASSERT_EQ(1u, result.first.size());
    EXPECT_EQ("Task free since '93", result.first[0].title);
    ASSERT_EQ(1u, result.second.size());
    EXPECT_EQ("Error", result.second[0].ticker);
}

TEST(GoogleScriptApiTests, ParsesScriptLinks) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getGoogleTasks("links-url"))
        .WillOnce(Return(R"([{"key":"calendar","link":"https://example.test/calendar"}])"));

    GoogleScriptApi api("links-url");
    const auto links = api.getScriptLinks(retriever);

    ASSERT_EQ(1u, links.size());
    EXPECT_EQ("https://example.test/calendar", links.at("calendar"));
}

TEST(GoogleScriptApiTests, SortsCalendarEventsByStartTime) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getGoogleCalendarEvents("calendar-url"))
        .WillOnce(Return(R"({"events":[{"title":"Later","location":"Office","startDate":"2026-12-01 14:30:00","endDate":"2026-12-01 15:00:00"},{"title":"Earlier","location":"Home","startDate":"2026-12-01 09:00:00","endDate":"2026-12-01 09:30:00"}]})"));

    GoogleScriptApi api("unused-url");
    std::vector<GoogleScriptApi::Event> events;
    api.getCalendarEvents(retriever, "calendar-url", events);

    ASSERT_EQ(2u, events.size());
    EXPECT_EQ("Earlier", events[0]._summary);
    EXPECT_EQ("09:00", events[0]._startTime);
    EXPECT_EQ("Later", events[1]._summary);
    EXPECT_EQ("14:30", events[1]._startTime);
}

TEST(MarketApiTests, EncodesTickerAndParsesEquityInfo) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getStockInfo(
        "https://yahoo-finance15.p.rapidapi.com/api/v1/markets/stock/quotes?ticker=ACME%20%26%20CO",
        "test-key"))
        .WillOnce(Return(R"({"body":[{"symbol":"ACME & CO","regularMarketPrice":12.5,"regularMarketChange":0.75,"fiftyTwoWeekChangePercent":8.25}]})"));

    MarketApi api("test-key");
    const std::map<std::string, std::string> tickers{{"ACME & CO", "Acme Corp"}};
    std::vector<MarketApi::EquityInfo> equities;
    api.getEquityInfo(tickers, retriever, equities);

    ASSERT_EQ(1u, equities.size());
    EXPECT_EQ("Acme Corp", equities[0].Name);
    EXPECT_FLOAT_EQ(12.5f, equities[0].Value);
    EXPECT_FLOAT_EQ(0.75f, equities[0].DayChange);
    EXPECT_FLOAT_EQ(8.25f, equities[0].FiftyTwoWeekChangePercentage);
}

TEST(MlbApiTests, ParsesDivisionAndWildCardStandings) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getSportsData("mlb-url"))
        .WillOnce(Return(R"({"alEast":[{"team":"Blue Jays","wins":90,"losses":72,"divisionGamesBack":"2.0"}],"wcStandings":[{"team":"Blue Jays","gamesPlayed":162,"wcGamesBack":"1.0"}]})"));

    MlbApi api("mlb-url");
    std::vector<MlbApi::TeamStanding> divisionStandings;
    std::vector<MlbApi::WildCardStanding> wildCardStandings;
    api.getStandings(retriever, divisionStandings, wildCardStandings);

    ASSERT_EQ(1u, divisionStandings.size());
    EXPECT_EQ("Jays", divisionStandings[0].Team);
    EXPECT_EQ(90, divisionStandings[0].Wins);
    EXPECT_EQ(72, divisionStandings[0].Losses);
    ASSERT_EQ(1u, wildCardStandings.size());
    EXPECT_EQ("Jays", wildCardStandings[0].Team);
    EXPECT_EQ(162, wildCardStandings[0].GamesPlayed);
}

TEST(NhlApiTests, ParsesTeamsByDivision) {
    MockDataRetriever retriever;
    EXPECT_CALL(retriever, getSportsData("nhl-url"))
        .WillOnce(Return(R"({"Atlantic":[{"teamName":"Team A","wins":40,"gamesPlayed":60,"losses":15,"points":85}]})"));

    NhlApi api("nhl-url");
    std::map<std::string, std::vector<NhlApi::TeamStanding>> standings;
    api.getStandings(retriever, standings);

    ASSERT_EQ(1u, standings["Atlantic"].size());
    EXPECT_EQ("Team A", standings["Atlantic"][0].Team);
    EXPECT_EQ(60, standings["Atlantic"][0].GamesPlayed);
    EXPECT_EQ(40, standings["Atlantic"][0].Wins);
    EXPECT_EQ(15, standings["Atlantic"][0].Losses);
    EXPECT_EQ(85, standings["Atlantic"][0].Points);
}
