#include <vector>
#include <queue>
#include <iostream>

using namespace std;

struct Cell { int x, y; };

vector<vector<int>> maze = {
    {0,1,0,0,0},
    {0,1,0,1,0},
    {0,0,0,1,0},
    {1,1,0,1,0},
    {0,0,0,0,0}
};

vector<Cell> SolveMaze(Cell start, Cell end) {
    int rows = maze.size();
    int cols = maze[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols,false));
    vector<vector<Cell>> parent(rows, vector<Cell>(cols,{-1,-1}));
    queue<Cell> q;
    q.push(start); visited[start.x][start.y] = true;

    int dx[4]={0,0,1,-1};
    int dy[4]={1,-1,0,0};

    while(!q.empty()){
        Cell cur = q.front(); q.pop();
        if(cur.x==end.x && cur.y==end.y) break;

        for(int i=0;i<4;i++){
            int nx=cur.x+dx[i], ny=cur.y+dy[i];
            if(nx>=0 && nx<rows && ny>=0 && ny<cols && maze[nx][ny]==0 && !visited[nx][ny]){
                visited[nx][ny]=true;
                parent[nx][ny]=cur;
                q.push({nx,ny});
            }
        }
    }

    // Reconstruct path
    vector<Cell> path;
    Cell cur=end;
    while(cur.x!=-1){
        path.push_back(cur);
        cur=parent[cur.x][cur.y];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    Cell start={0,0}, end={4,4};
    vector<Cell> path = SolveMaze(start,end);
    for(auto c:path) cout<<"("<<c.x<<","<<c.y<<") ";
}
