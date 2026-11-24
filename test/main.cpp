#include <iostream>
#include <map>
#include "../lib/Api/src/GoogleScriptApi.h"
#include "../lib/Api/src/MarketApi.h"
#include "WinDataRetriever.h"
#include "../Links.h"


int main(int argc, char **argv) {
    std::cout << "Hello" << std::endl;
    WinDataRetriever dataRetriever;
    GoogleScriptApi api(GOOGLE_LINKS_URL);
    const auto linksMap = api.getScriptLinks(dataRetriever);
    
    return 0;
}
