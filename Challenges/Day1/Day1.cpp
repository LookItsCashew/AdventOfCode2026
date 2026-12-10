#include "../../Headers.h"

using namespace std;

array<int, 3> find_top_3_badges(map<int, int> *badge_freq)
{
    array<int, 3> top_3 = { 0, 0, 0 };
    
    int i = 0;
    while (i <= 2)
    {
        auto max_it = max_element(
            badge_freq->begin(), 
            badge_freq->end(), 
            [](const auto& a, const auto& b) { return a.second < b.second; }
        );
        
        top_3.at(i) = max_it->first;
        auto cleared_it = badge_freq->erase(max_it);

        i++;
    }
    
    return top_3;
}

array<int, 3> find_lowest_3_badges(map<int, int> *badge_freq)
{
    array<int, 3> lowest_3 = { 0, 0, 0 };

    int i = 0;
    while (i <= 2)
    {
        auto min_it = min_element(
            badge_freq->begin(),
            badge_freq->end(),
            [](const auto& a, const auto& b) { return a.second < b.second; }
        );

        lowest_3.at(i) = min_it->first;
        auto cleared_it = badge_freq->erase(min_it);

        i++;
    }

    return lowest_3;
}

int main()
{
    println("+++ Day 1 challenge +++");

    filesystem::path filePath = filesystem::current_path()
        .parent_path()
        .parent_path()
        .append("ChallengeInputs")
        .append("Day1Input.txt");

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
    
    int last_badge = 0;
    map<int, int> freq_map;
    for (int badge : badges)
    {
        if (badge == last_badge) { continue; }

        print("Finding frequency of badge ID: {} - ", badge);
        int freq = count(badges.begin(), badges.end(), badge);
        println("{}", freq);
        freq_map.insert({ badge, freq });
        last_badge = badge;
    }

    auto top_3 = find_top_3_badges(&freq_map);
    auto bottom_3 = find_lowest_3_badges(&freq_map);
    println("The top 3 badges are {0}, {1}, and {2}", top_3[0], top_3[1], top_3[2]);
    println("Product of badge IDs: {}", top_3[0] * top_3[1] * top_3[2]);

    println("The lowest 3 badges are {0}, {1}, and {2}", bottom_3[0], bottom_3[1], bottom_3[2]);
    println("Product of badge IDs: {}", bottom_3[0] * bottom_3[1] * bottom_3[2]);

    return EXIT_SUCCESS;
}