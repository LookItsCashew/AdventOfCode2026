#include "../../Headers.h"

using namespace std;

array<int, 3> findTop3Badges(map<int, int> *badgeFreq)
{
    array<int, 3> top3 = { 0, 0, 0 };
    
    int i = 0;
    while (i <= 2)
    {
        auto maxIt = max_element(
            badgeFreq->begin(), 
            badgeFreq->end(), 
            [](const auto& a, const auto& b) { return a.second < b.second; }
        );
        
        top3.at(i) = maxIt->first;
        auto clearedIt = badgeFreq->erase(maxIt);

        i++;
    }
    
    return top3;
}

array<int, 3> findLowest3Badges(map<int, int> *badgeFreq)
{
    array<int, 3> lowest3 = { 0, 0, 0 };

    int i = 0;
    while (i <= 2)
    {
        auto minIt = min_element(
            badgeFreq->begin(),
            badgeFreq->end(),
            [](const auto& a, const auto& b) { return a.second < b.second; }
        );

        lowest3.at(i) = minIt->first;
        auto clearedIt = badgeFreq->erase(minIt);

        i++;
    }

    return lowest3;
}

int main()
{
    println("+++ Day 1 challenge +++");

    filesystem::path filePath = CHALLENGE_INPUT_BASE_PATH.append("Day1Input.txt");

    if (!filesystem::exists(filePath)) { return EXIT_FAILURE; }

    vector<int> badges;

    string fileContents;
    fstream inputFile(filePath);
    while (getline(inputFile, fileContents))
    {
        // String-to-int
        int converted = stoi(fileContents);
        badges.push_back(converted);
    }
    inputFile.close();

    sort(badges.begin(), badges.end());
    
    int lastBadge = 0;
    map<int, int> freqMap;
    for (int badge : badges)
    {
        if (badge == lastBadge) { continue; }

        print("Finding frequency of badge ID: {} - ", badge);
        int freq = count(badges.begin(), badges.end(), badge);
        println("{}", freq);
        freqMap.insert({ badge, freq });
        lastBadge = badge;
    }

    auto top3 = findTop3Badges(&freqMap);
    auto bottom3 = findLowest3Badges(&freqMap);
    println("The top 3 badges are {0}, {1}, and {2}", top3[0], top3[1], top3[2]);
    println("Product of badge IDs: {}", top3[0] * top3[1] * top3[2]);

    println("The lowest 3 badges are {0}, {1}, and {2}", bottom3[0], bottom3[1], bottom3[2]);
    println("Product of badge IDs: {}", bottom3[0] * bottom3[1] * bottom3[2]);

    return EXIT_SUCCESS;
}