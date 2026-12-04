#include <bits/stdc++.h>
using namespace std;

class Better
{
    public:
        bool validBox(vector<vector<char>> &board, int sr, int er, int sc, int ec)
        {
            unordered_set<char> st; //unordered set has time complexity O(1) for insertion & search
            for(int i=sr; i<=er; i++) 
            {
                for(int j=sc; j<=ec; j++)
                {
                    if(board[i][j] == '.')
                        continue;
                    if(st.find(board[i][j]) != st.end())
                        return false;
                    st.insert(board[i][j]);
                }
            }
            return true;
        }
        bool isValidSudoku(vector<vector<char>> &board)
        {
            //validate rows
            for(int row=0; row<9; row++)
            {
                unordered_set<char> st;
                for(int col=0; col<9; col++)
                {
                    if(board[row][col] == '.')
                        continue;
                    if(st.find(board[row][col]) != st.end())
                        return false;
                    st.insert(board[row][col]);
                }
            }

            //validate columns
            for(int col=0; col<9; col++)
            {
                unordered_set<char> st;
                for(int row=0; row<9; row++)
                {
                    if(board[row][col] == '.')
                        continue;
                    if(st.find(board[row][col]) != st.end())
                        return false;
                    st.insert(board[row][col]);
                }
            }

            //validate 3x3 boxes
            for(int sr=0; sr<9; sr+=3)
            {
                int er = sr + 2;
                for(int sc=0; sc<9; sc+=3)
                {
                    int ec = sc + 2;
                    if(!validBox(board, sr, er, sc, ec))
                        return false;
                }
            }
            return true;
        }
};

class Optimal
{
    public:
        bool isValidSudoku(vector<vector<char>> &board)
        {
            unordered_set<string> st;
            for(int i=0; i<9; i++)
            {
                for(int j=0; j<9; j++)
                {
                    if(board[i][j] == '.')
                        continue;
                    
                    string row = string(1, board[i][j]) + "_ROW_" + to_string(i);
                    string col = string(1, board[i][j]) + "_COL_" + to_string(j);
                    string box = string(1, board[i][j]) + "_BOX_" + to_string(i/3) + "_" + to_string(j/3);

                    if(st.find(row) != st.end() || st.find(col) != st.end() || st.find(box) != st.end())
                        return false;
                    st.insert(row);
                    st.insert(col);
                    st.insert(box);
                }
            }
            return true;
        }
};
int main()
{
    vector<vector<char>> board = {{'5', '3', '.', '.', '7', '.', '.', '.', '.'},
                                  {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
                                  {'.', '9', '8', '.', '.', '.', '.', '6', '.'}, 
                                  {'8', '.', '.', '.', '6', '.', '.', '.', '3'}, 
                                  {'4', '.', '.', '8', '.', '3', '.', '.', '1'}, 
                                  {'7', '.', '.', '.', '2', '.', '.', '.', '6'}, 
                                  {'.', '6', '.', '.', '.', '.', '2', '8', '.'}, 
                                  {'.', '.', '.', '4', '1', '9', '.', '.', '5'}, 
                                  {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};
    Better obj;
    bool res = obj.isValidSudoku(board);
    cout<<"Better Approach"<<endl;
    cout<<"Board is: "<<res<<endl<<endl;

    Optimal obj1;
    bool res1 = obj1.isValidSudoku(board);
    cout<<"Optimal Solution"<<endl;
    cout<<"Board is: "<<res1;
    return 0;
}