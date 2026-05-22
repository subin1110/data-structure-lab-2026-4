#include "Location2D.h"
#include <stack>
#include <deque>
#include <stdio.h>
using namespace std;
#define MAZE_SIZE 6

char map[MAZE_SIZE][MAZE_SIZE] = {
	{'1', '1', '1', '1', '1', '1'},
	{'e', '0', '1', '0', '0', '1'},
	{'1', '0', '0', '0', '1', '1'},
	{'1', '0', '1', '0', '1', '1'},
	{'1', '0', '1', '0', '0', 'x'},
	{'1', '1', '1', '1', '1', '1'}
};

bool isValidLoc(int r, int c) {
	if (r < 0 || c < 0 || r >= MAZE_SIZE || c >= MAZE_SIZE) return false;
	else return map[r][c] == '0' || map[r][c] == 'x';
}

bool visited[MAZE_SIZE][MAZE_SIZE];

void initVisited() {
    for (int i = 0; i < MAZE_SIZE; i++)
        for (int j = 0; j < MAZE_SIZE; j++)
            visited[i][j] = false;
}

void DFS() {
    stack<Location2D> locStack;
    initVisited();

    locStack.push(Location2D(1, 0));

    printf("DFS 결과:\n");

    while (locStack.empty() == false) {
        Location2D here = locStack.top();
        locStack.pop();

        int r = here.row;
        int c = here.col;

        if (visited[r][c]) continue;
        visited[r][c] = true;

        printf("(%d, %d) -> ", r, c);

        if (map[r][c] == 'x') {
            printf("미로 탐색 성공\n");
            return;
        }

        map[r][c] = '.';

        if (isValidLoc(r - 1, c)) locStack.push(Location2D(r - 1, c));
        if (isValidLoc(r + 1, c)) locStack.push(Location2D(r + 1, c));
        if (isValidLoc(r, c - 1)) locStack.push(Location2D(r, c - 1));
        if (isValidLoc(r, c + 1)) locStack.push(Location2D(r, c + 1));
    }

    printf("미로 탐색 실패\n");
}


void BFS() {
    deque<Location2D> q;
    initVisited();

    q.push_front(Location2D(1, 0));

    printf("BFS 결과:\n");

    while (!q.empty()) {
        Location2D here = q.front();
        q.pop_front();

        int r = here.row;
        int c = here.col;

        if (visited[r][c]) continue;
        visited[r][c] = true;

        printf("(%d, %d) -> ", r, c);

        if (map[r][c] == 'x') {
            printf("미로 탐색 성공\n");
            return;
        }

        map[r][c] = '.';

        if (isValidLoc(r - 1, c)) q.push_front(Location2D(r - 1, c));
        if (isValidLoc(r + 1, c)) q.push_front(Location2D(r + 1, c));
        if (isValidLoc(r, c - 1)) q.push_front(Location2D(r, c - 1));
        if (isValidLoc(r, c + 1)) q.push_front(Location2D(r, c + 1));
    }

    printf("미로 탐색 실패\n");
}

int main() {
    int ds_num;

    printf("DFS데이터 구조 선택: 1. stack, 2. deque\n");
    scanf_s("%d", &ds_num);
    stack<Location2D> locStack;
    switch (ds_num) {
    case 1:
        printf("DFS 실행\n");
        DFS();
        break;

    case 2:
        printf("BFS 실행\n");
        BFS();
        break;

    default:
        printf("잘못된 입력\n");
        break;
    }

    return 0;

}