
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <thread>
#include <chrono>
#include <fstream>

using namespace std;

const int N = 64;

// Directions for the 8 neighboring cells
int dx[8]{-1, -1, -1, 0, 0, 1, 1, 1};
int dy[8]{-1, 0, 1, -1, 1, -1, 0, 1};

// ================= FILE FUNCTIONS =================

// Read grid pattern from file (* alive, . dead)
bool readPatternFromFile(const string &filename, vector<vector<int>> &grid)
{
    ifstream in(filename);
    if (!in)
    {
        cerr << "Error: cannot open pattern file: " << filename << endl;
        return false;
    }

    char ch;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            in >> ch;
            grid[i][j] = (ch == '*') ? 1 : 0;
        }
    }

    return true;
}

// Write grid pattern to file
void writePatternToFile(const string &filename, const vector<vector<int>> &grid, bool append = true)
{
    ofstream out(filename, append ? ios::app : ios::out);

    if (!out)
    {
        cerr << "Error: cannot open output file: " << filename << endl;
        return;
    }

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            out << (grid[i][j] ? '*' : '.');
        }
        out << '\n';
    }

    out << '\n';
}

// ================= SIMULATION FUNCTIONS =================

// Count alive neighbors
int countNeighbors(const vector<vector<int>> &grid, int x, int y)
{
    int count = 0;
    for (int i = 0; i < 8; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && nx < N && ny >= 0 && ny < N)
            count += grid[nx][ny];
    }
    return count;
}

bool inSet(int value, const vector<int> &set)
{
    for (int v : set)
        if (v == value)
            return true;
    return false;
}

bool probabilityCheck(int percent)
{
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100);
    return dist(gen) <= percent;
}

vector<vector<int>> stepWorld(const vector<vector<int>> &grid, string worldType, int probability)
{
    vector<vector<int>> newGrid(N, vector<int>(N, 0));

    vector<int> bornSet = {3, 6, 7, 8};
    vector<int> staySet = {3, 4, 6, 7, 8};
    vector<int> dieSet = {0, 1, 2, 5};

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            int neighbors = countNeighbors(grid, i, j);

            if (worldType == "definite")
            {
                if (grid[i][j] == 0 && inSet(neighbors, bornSet))
                    newGrid[i][j] = 1;
                else if (grid[i][j] == 1 && inSet(neighbors, staySet))
                    newGrid[i][j] = 1;
            }
            else if (worldType == "likely")
            {
                if (grid[i][j] == 0 && inSet(neighbors, bornSet))
                {
                    if (probabilityCheck(probability))
                        newGrid[i][j] = 1;
                }
                else if (grid[i][j] == 1 && inSet(neighbors, staySet))
                {
                    if (probabilityCheck(probability))
                        newGrid[i][j] = 1;
                }
                else if (grid[i][j] == 1 && inSet(neighbors, dieSet))
                {
                    newGrid[i][j] = probabilityCheck(probability) ? 0 : 1;
                }
            }
        }
    }

    return newGrid;
}

// Draw world to console
void draw_world(const vector<vector<int>> &grid)
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            cout << (grid[i][j] ? '*' : '.');
        cout << '\n';
    }
}

// ================= MAIN =================

int main()
{
    vector<vector<int>> grid(N, vector<int>(N, 0));

    int steps;
    string worldType;
    int probability = 100;

    cout << "Enter world type (definite / likely): ";
    cin >> worldType;

    if (worldType == "likely")
    {
        cout << "Enter probability (0-100): ";
        cin >> probability;
    }

    cout << "Enter number of steps: ";
    cin >> steps;

    // Choose input method
    cout << "Load initial grid from file? (y/n): ";
    char choice;
    cin >> choice;

    if (choice == 'y')
    {
        string filename;
        cout << "Enter input filename: ";
        cin >> filename;

        if (!readPatternFromFile(filename, grid))
            return 1;
    }
    else
    {
        cout << "Enter initial 64x64 grid (0 dead, 1 alive):\n";
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                cin >> grid[i][j];
    }

    // Simulation loop
    for (int s = 0; s < steps; s++)
    {
        system("cls"); // or "clear" on Mac/Linux

        cout << "Step " << s + 1 << endl;
        draw_world(grid);

        this_thread::sleep_for(chrono::milliseconds(300));

        grid = stepWorld(grid, worldType, probability);
    }

    //  Save result
    cout << "\nSave final pattern to file? (y/n): ";
    cin >> choice;

    if (choice == 'y')
    {
        string outFile;
        cout << "Enter output filename: ";
        cin >> outFile;

        writePatternToFile(outFile, grid, false);
        cout << "Saved successfully.\n";
    }

    return 0;
}