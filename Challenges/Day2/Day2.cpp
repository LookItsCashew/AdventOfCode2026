#include "../../Headers.h"

using namespace std;
namespace fs = filesystem;

int main()
{
    println("+++ Day 2 challenge +++");

    fs::path input_path = CHALLENGE_INPUT_BASE_PATH.append("Day2Input.txt");
    if (!fs::exists(input_path)) { return EXIT_FAILURE; }

    string file_contents;
    ifstream file_stream(input_path);
    // File is a single line
    getline(file_stream, file_contents);
    file_stream.close();

    println("Robot's program: {}", file_contents);

    return EXIT_SUCCESS;
}