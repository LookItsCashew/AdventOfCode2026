#include "../../Headers.h"

using namespace std;
namespace fs = filesystem;

class PathSolver
{
    string checkpointPattern = "roygbv";
    char initialCheckpoint = 'r';
    char currCheckpoint;

    public:
        int distanceCovered = 0;

        PathSolver()
        {
            this->currCheckpoint = this->initialCheckpoint;
        }

        void solveRobotPathDist(string checkpointPath)
        {
            this->distanceCovered += this->distanceToNextCheckpoint(checkpointPath.at(0));
            for (int i = 0; i < checkpointPath.length(); i++)
            {
                if (i + 1 == checkpointPath.length()) { break; }

                this->currCheckpoint = checkpointPath.at(i);

                this->distanceCovered += this->distanceToNextCheckpoint(checkpointPath.at(i + 1));
            }
        }

        void optimizePath(string origPath)
        {
            string newPath;
            // get count of each character in path
            int rCount = count(origPath.begin(), origPath.end(), 'r');
            int oCount = count(origPath.begin(), origPath.end(), 'o');
            int yCount = count(origPath.begin(), origPath.end(), 'y');
            int gCount = count(origPath.begin(), origPath.end(), 'g');
            int bCount = count(origPath.begin(), origPath.end(), 'b');
            int vCount = count(origPath.begin(), origPath.end(), 'v');
        }

    private:
        int distanceToNextCheckpoint(char nextChkpt)
        {
            int len = this->checkpointPattern.length();
            if (this->currCheckpoint == nextChkpt) { return len; }

            int dist = 0;
            int currPatternIdx = this->checkpointPattern.find(this->currCheckpoint);
            int nextPatternIdx = this->checkpointPattern.find(nextChkpt);
            
            if (nextPatternIdx < currPatternIdx) // loop back to beginning
            {
                int distToEnd = (len - 1) - currPatternIdx;
                int distFromStart = 1 + nextPatternIdx;
                dist = distToEnd + distFromStart;
            }
            else
            {
                dist = nextPatternIdx - currPatternIdx;
            }
            return dist;
        }
};

int main()
{
    println("+++ Day 2 challenge +++");

    fs::path inputPath = CHALLENGE_INPUT_BASE_PATH.append("Day2Input.txt");
    if (!fs::exists(inputPath)) { return EXIT_FAILURE; }

    string fileContents;
    ifstream fileStream(inputPath);
    // File is a single line
    getline(fileStream, fileContents);
    fileStream.close();

    println("Robot's program: {}", fileContents);
    PathSolver solver;
    solver.solveRobotPathDist(fileContents);
    println("Distance traveled: {}", solver.distanceCovered);

    return EXIT_SUCCESS;
}