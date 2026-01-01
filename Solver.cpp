#include<bits/stdc++.h>

using namespace std;

bool isValid(int num, int row, int col, vector<vector<int>> &board)
{
    // check row
    for(int j=0; j<9; j++)
    {
        if(board[row][j]==num)
        {
            return false;
        }
    }
    // check col
    for(int i=0; i<9; i++)
    {
        if(board[i][col]==num)
        {
            return false;
        }
    }

    //check square
    int starti=3*(row/3);
    int startj=3*(col/3);
    for(int dx=0; dx<3; dx++)
    {
        for(int dy=0; dy<3; dy++)
        {
            if(board[starti+dx][startj+dy]==num)
            {
                return false;
            }
        }
    }

    return true;
}

void printboard(vector<vector<int>> &board)
{
    for(auto row:board)
    {
        for(auto cell:row)
        {
            cout<<cell<<" ";
        }
        cout<<"\n";
    }
}

bool fillCell(vector<vector<int>> &board, int i, int j)
{
    if(i==9)
    {
        printboard(board);
        return true;
    }

    int next_i=i;
    int next_j=j+1;
    if(next_j==9)
    {
        next_i++;
        next_j=0;
    }
    if(board[i][j]!=0)
    {
        return fillCell(board,next_i,next_j);
    }
    for(int num=1; num<=9; num++)
    {
        if(isValid(num,i,j,board))
        {
            board[i][j]=num;

            if(fillCell(board, next_i, next_j))
                return true;

            board[i][j] = 0;
        }
    }

    return false;
}

int main(){
    vector<vector<int>> board={
        {0,0,7,1,0,0,0,6,0},
        {1,0,5,2,0,8,0,0,0},
        {6,0,0,0,0,7,1,2,0},
        {3,1,2,4,0,5,0,0,8},
        {0,0,6,0,9,0,2,0,0},
        {0,0,0,0,0,3,0,0,1},
        {0,0,1,0,0,4,9,8,6},
        {8,0,3,9,0,6,0,0,0},
        {0,6,0,0,8,2,7,0,3}
    };
    fillCell(board,0,0);
}