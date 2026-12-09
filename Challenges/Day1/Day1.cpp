#include "../../Headers.h"

using namespace std;

array<int, 3> find_top_3_badges(map<int, int> *badge_freq)
{
    array<int, 3> top_3 = { 0, 0, 0 };
    return top_3;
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
    fstream InputFile(filePath);
    while (getline(InputFile, fileContents))
    {
        // String-to-int
        int converted = stoi(fileContents);
        badges.push_back(converted);
    }
    InputFile.close();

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

    return EXIT_SUCCESS;
}