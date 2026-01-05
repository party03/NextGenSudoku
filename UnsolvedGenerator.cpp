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

bool isValid(Grid & board, int r, int c, int val)
{
    for(int i=0; i<9; i++)
    {
        if(board[r][i]==val) return false;
        if(board[i][c]==val) return false;
    }

    int sr=(r/3)*3;
    int sc=(c/3)*3;

    for(int i=sr; i<sr+3; i++)
    {
        for(int j=sc; j<sc+3; j++)
        {
            if(board[i][j]==val)
            {
                return false;
            }
        }
    }

    return true;
}

void solveAndCount(Grid &board, int &count, int limit=2)
{
    if(count>=limit)
    {
        return;
    }

    for(int i=0; i<9; i++)
    {
        for(int j=0; j<9; j++)
        {
            if(board[i][j]==0)
            {
                for(int val=1; val<=9; val++)
                {
                    if(isValid(board,i,j,val))
                    {
                        board[i][j]=val;
                        solveAndCount(board,count,limit);
                        board[i][j]=0;
                    }
                }
            }
            return;
        }
    }

    count++;
    return;
}

bool hasUniqueSolution(Grid &puzzle)
{
    Grid copy=puzzle;
    int solCount=0;
    solveAndCount(copy,solCount);
    return solCount==1;
}

Grid randomGenerateUnsolved(Grid &source, int target)
{
    Grid unsolved=source;
    
    vector<pair<int,int>> cells;
    for(int i=0; i<9; i++)
    {
        for(int j=0; j<9; j++)
        {
            cells.push_back({i,j});
        }
    }

    random_shuffle(cells.begin(),cells.end());
    int filled=81;
    for(auto p: cells)
    {
        int r=p.first;
        int c=p.second;
        if(filled<=target) break;
        int backup=unsolved[r][c];
        unsolved[r][c]=0;

        if(!hasUniqueSolution(unsolved))
        {
            unsolved[r][c]=backup;
        }
        else{
            filled--;
        }
    }

    return unsolved;
}

void loadAndCreateUnsolved(Grid &source, string fromfile, string tofile)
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
        source.clear();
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
            source.push_back(row);

            if(i<8)
            getline(file,line);
        }

        writeInFile(randomGenerateUnsolved(source,51),true,tofile);
        writeInFile(randomGenerateUnsolved(source,45),true,tofile);
        writeInFile(randomGenerateUnsolved(source,39),true,tofile);
        writeInFile(randomGenerateUnsolved(source,31),true,tofile);
        writeInFile(randomGenerateUnsolved(source,26),true,tofile);
        writeInFile(randomGenerateUnsolved(source,20),true,tofile);
    }
}


int main()
{
    Grid source;
    //to clear the file content initially
    ofstream ofs;
    ofs.open("unsolvedSudokus.txt", ofstream::out | ofstream::trunc);
    ofs.close();

    loadAndCreateUnsolved(source, "solvedSudokus.txt", "unsolvedSudokus.txt");
}