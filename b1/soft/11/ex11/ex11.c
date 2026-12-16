#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int Grid[9][9];
    int ROW[9][9];
    int COL[9][9];
    int BLOCK[9][9];
} GRID;


// マス目の行と列をもとに、ブロックの番号を返す
int get_block(int x, int y) {
    return (x / 3) * 3 + (y / 3);
}

/*
    盤面が完成しているか判定する
    すべてのマスが0であることは、
    get_candidates及び、place_number
    により条件を満たす数字のみを置いていることにより保証される

*/

bool is_complete(GRID *grid) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid->Grid[i][j] == 0) return false;
        }
    }

    return true;
}


// あるマスに置ける数字をビットで管理する
// 0～8 が数字 1～9 に対応
int get_candidates(GRID *grid, int row, int col) {
    int mask = 0;
    int block = get_block(row, col);

    for (int n = 0; n < 9; n++) {
        if (!grid->ROW[row][n] &&
            !grid->COL[col][n] &&
            !grid->BLOCK[block][n]) {
            mask |= (1 << n);
        }
    }

    return mask;
}


// 数字を配置し、管理配列を更新する
void place_number(GRID *grid, int row, int col, int num) {
    int block = get_block(row, col);

    grid->Grid[row][col] = num;
    grid->ROW[row][num - 1] = true;
    grid->COL[col][num - 1] = true;
    grid->BLOCK[block][num - 1] = true;
}


// ビットが立っている数を数える
int count_bits(int mask) {
    int cnt = 0;

    while (mask) {
        cnt += mask & 1;
        mask >>= 1;
    }

    return cnt;
}


// DFSで解を1つ求める
bool dfs(GRID *grid) {

    // 完了判定
    if (is_complete(grid)) return true;

    int min_candidates = 10;
    int best_row = -1;
    int best_col = -1;
    int best_mask = 0;

    // 確定できるマスを埋める
    while (true) {

        bool changed = false;

        min_candidates = 10;
        best_row = -1;
        best_col = -1;
        best_mask = 0;

        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {

                if (grid->Grid[i][j] != 0) continue;

                int mask = get_candidates(grid, i, j);
                int cnt = count_bits(mask);

                // 候補が0個なら矛盾
                if (cnt == 0) return false;

                // 候補が1個なら確定
                if (cnt == 1) {

                    int num = 1;

                    while (!(mask & (1 << (num - 1)))) {
                        num++;
                    }

                    place_number(grid, i, j, num);

                    changed = true;
                    break;
                }

                // 候補数最小のマスを記録
                if (cnt < min_candidates) {
                    min_candidates = cnt;
                    best_row = i;
                    best_col = j;
                    best_mask = mask;
                }
            }

            if (changed) break;
        }

        // 1マス確定したら盤面を再評価
        if (changed) continue;

        // 確定できるマスがなくなった
        break;
    }

    // 確定処理だけで完成した場合
    if (is_complete(grid)) return true;

    // 候補となる数字を配列に格納
    int candidates[9];
    int cnt = 0;

    for (int n = 1; n <= 9; n++) {
        if (best_mask & (1 << (n - 1))) {
            candidates[cnt++] = n;
        }
    }

    // 同じ盤面のみの出力を避けるためcandidatesをランダムに並び替える
    for (int i = cnt - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = candidates[i];
        candidates[i] = candidates[j];
        candidates[j] = temp;
    }

    // 候補を試す
    for (int i = 0; i < cnt; i++) {

        int n = candidates[i];

        // 現在の盤面をコピーして仮定する
        GRID next = *grid;

        place_number(&next, best_row, best_col, n);

    // 再帰的に探索
    if (dfs(&next)) {
        *grid = next;
        return true;
    }
}

    // すべての候補で失敗
    return false;
}


// 数独の盤面を表示する
void grid_print(int grid[9][9]) {

    for (int i = 0; i < 9; i++) {

        for (int j = 0; j < 9; j++) {

            if (j > 0) {
                if (j % 3 == 0) {
                    printf(" | ");
                } else {
                    printf(" ");
                }
            }

            printf("%d", grid[i][j]);
        }

        printf("\n");

        if (i == 2 || i == 5) {
            printf("------+-------+------\n");
        }
    }
}


int main() {

    //乱数の初期意を設定する
    srand((unsigned int)time(NULL));

    int input_size;
    int row, col, num;

    // すべての配列を0で初期化
    GRID initial_Grid = {0};

    printf("Please enter the number of times to specify the element (from 0 to 81)\n");

    if (scanf("%d", &input_size) != 1 ||
        input_size < 0 || input_size > 81) {
        printf("Invalid input.\n");
        return 1;
    }

    if (input_size > 0) {
        printf("Enter row, column and number. Example: 1 2 3\n");
    }

    for (int i = 0; i < input_size; i++) {

        char Row, Col, Num;

        if (scanf(" %c %c %c", &Row, &Col, &Num) != 3) {
            printf("Invalid input.\n");
            return 1;
        }

        if (Row < '1' || Row > '9' ||
            Col < '1' || Col > '9' ||
            Num < '1' || Num > '9') {

            printf("This input was ignored due to being invalid.\n");
            continue;
        }

        row = Row - '0' - 1;
        col = Col - '0' - 1;
        num = Num - '0';

        // 同じマスへの重複入力を防止
        if (initial_Grid.Grid[row][col] != 0) {
            printf("This cell is already occupied.\n");
            continue;
        }

        // 行の重複チェック
        if (initial_Grid.ROW[row][num - 1]) {
            printf("The number %d already exists in that row.\n", num);
            continue;
        }

        // 列の重複チェック
        if (initial_Grid.COL[col][num - 1]) {
            printf("The number %d already exists in that column.\n", num);
            continue;
        }

        // ブロックの重複チェック
        int block = get_block(row, col);
        if (initial_Grid.BLOCK[block][num - 1]) {
            printf("The number %d already exists in that block.\n", num);
            continue;
        }

        // 数字を配置
        place_number(&initial_Grid, row, col, num);
    }

    // DFSによって解を1つ求める
    if (dfs(&initial_Grid)) {
        printf("\nSolved Sudoku:\n");
        grid_print(initial_Grid.Grid);
    } else {
        printf("\nNo solution exists.\n");
        return 1;
    }

    return 0;
}
