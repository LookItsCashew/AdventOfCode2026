#include "../../Headers.h"

using namespace std;

int main()
{
    println("+++ Day 1 challenge +++");

    filesystem::path filePath = "C:\\Coding\\AdventOfCode2026\\ChallengeInputs\\Day1Input.txt";

    if (!filesystem::exists(filePath)) { return EXIT_FAILURE; }

    vector<int> badges;

    string fileContents;
    fstream InputFile(filePath);
    while (getline(InputFile, fileContents))
    {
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



    return EXIT_SUCCESS;
}