#include<bits/stdc++.h>
using namespace std;
using Grid = vector<vector<int>>;

void writeInFile(const Grid& g, bool append, string tofile) {
    ofstream file;
    if (append)
        file.open(tofile, ios::app);
    else
        file.open(tofile, ios::trunc);

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            file << g[i][j];
            if (j < 8) file << ",";
        }
        file << "\n";
    }
    file << "\n";
    file.close();
}

//transformation functions start here
void swapNumbers(Grid& g, int a, int b) {
    for (auto& row : g) {
        for (int& x : row) {
            if (x == a) x = b;
            else if (x == b) x = a;
        }
    }
}
void swapRows(Grid& g, int r1, int r2) {
    swap(g[r1 - 1], g[r2 - 1]);
}
void swapCols(Grid& g, int c1, int c2) {
    for (int i = 0; i < 9; i++)
        swap(g[i][c1 - 1], g[i][c2 - 1]);
}
void rotate180(Grid& g) {
    reverse(g.begin(), g.end());
    for (auto& row : g)
        reverse(row.begin(), row.end());
}
void rotate90(Grid& g) {
    Grid temp(9, vector<int>(9));
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            temp[j][8 - i] = g[i][j];
    g = temp;
}
void swapColumnBlocks(Grid& g) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 3; j++)
            swap(g[i][j], g[i][j + 3]);
}
void swapRowBlocks(Grid& g) {
    for (int i = 0; i < 3; i++)
        swap(g[i], g[i + 3]);
}
//transformation functions end here

void saveTransformations(Grid &source, string tofile)
{
    writeInFile(source, true, tofile);

    swapNumbers(source, 1, 7);
    writeInFile(source, true, tofile);

    swapRows(source, 1, 3);
    writeInFile(source, true, tofile);

    rotate180(source);
    writeInFile(source, true, tofile);

    swapCols(source, 4, 6);
    writeInFile(source, true, tofile);

    swapCols(source, 1, 2);
    writeInFile(source, true, tofile);

    swapColumnBlocks(source);
    writeInFile(source, true, tofile);

    swapNumbers(source, 6, 4);
    writeInFile(source, true, tofile);

    swapRowBlocks(source);
    writeInFile(source, true, tofile);

    rotate90(source);
    writeInFile(source, true, tofile);

    swapCols(source, 4, 5);
    writeInFile(source, true, tofile);
}

void loadAndCreateSolved(Grid &A, string fromfile, string tofile)
{
    ifstream file(fromfile);
    if(!file)
    {
        cerr<<"Error opening file\n";
        return;
    }

    string line;
    while(1)
    {
        A.clear();
        while(getline(file,line) && line.empty()) {}

        if(!file)
        {
            break;  //this is for EOF
        }

        for(int i=0; i<9; i++)
        {
            vector<int> row;
            stringstream ss(line);

            string token;
            while(getline(ss,token,','))
            {
                row.push_back(stoi(token));
            }

            if(row.size()!=9)
            {
                cerr<<"Invalid row size"<<"\n";
                return;
            }
            A.push_back(row);

            if(i<8)
            getline(file,line);
        }
        saveTransformations(A,tofile);
    }
}


int main()
{
    Grid source;

    //to clear the file content initially
    ofstream ofs;
    ofs.open("solvedSudokus.txt", ofstream::out | ofstream::trunc);
    ofs.close();

    loadAndCreateSolved(source, "seedSudoku.txt", "solvedSudokus.txt");
}