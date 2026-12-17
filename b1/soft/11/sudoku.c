
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct
{
    int grid[9][9];
    bool ROW[9][9];
    bool COL[9][9];
    bool BLOCK[9][9];
} GRID;


// 関数のプロトタイプ宣言
int get_block(int x, int y);

bool check_number(GRID *grid, int row, int col, int num);
void place_number(GRID *grid, int row, int col, int num);

bool input_type1(GRID *grid);
bool input_type2(GRID *grid);

bool is_complete(GRID *sudoku);
int get_candidates(GRID *grid, int row, int col);
int count_bits(int mask);
void shuffle(int array[], int size);
bool solve_sudoku(GRID *grid);

void grid_print(int grid[9][9]);


// メイン関数
int main()
{
    // 乱数の種を初期化
    srand((unsigned int)time(NULL));

    GRID Grid = {0};
    int command_type;

    printf("This is a Sudoku solver.\n");
    printf("If you want to display a randomly generated completed Sudoku grid, please enter 0.\n");
    printf("If you want to enter all the numbers manually, please enter 1.\n");
    printf("If you want to specify the row and column for each number, please enter 2.\n");

    if(scanf("%d", &command_type) != 1 ||
       command_type < 0 || command_type > 2)
    {
        printf("Invalid input.\n");
        return 1;
    }

    // scanfで残った改行文字を読み飛ばす
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF);

    if(command_type == 1 && !input_type1(&Grid))
    {
        printf("No solution exists.\n");
        return 1;
    }

    if(command_type == 2 && !input_type2(&Grid))
    {
        printf("No solution exists.\n");
        return 1;
    }

    // 数独を解く
    if(solve_sudoku(&Grid))
    {
        printf("\nSolved Sudoku:\n");
        grid_print(Grid.grid);
    }
    else
    {
        printf("\nNo solution exists.\n");
        return 1;
    }

    return 0;
}


// 以下、各関数の本体


// マス目の行と列をもとに、ブロックの番号を取得
int get_block(int x, int y)
{
    return (x / 3) * 3 + (y / 3);
}


// 数字が配置可能か判定
bool check_number(GRID *grid, int row, int col, int num)
{
    if(row < 0 || row >= 9 ||
       col < 0 || col >= 9 ||
       num < 1 || num > 9)
        return false;

    if(grid->grid[row][col] != 0)
        return false;

    int block = get_block(row, col);

    if(grid->ROW[row][num - 1] ||
       grid->COL[col][num - 1] ||
       grid->BLOCK[block][num - 1])
        return false;

    return true;
}


// 数字を配置し、管理配列を更新
void place_number(GRID *grid, int row, int col, int num)
{
    int block = get_block(row, col);

    grid->grid[row][col] = num;
    grid->ROW[row][num - 1] = true;
    grid->COL[col][num - 1] = true;
    grid->BLOCK[block][num - 1] = true;
}


// すべての要素を0～9に対応させて入力
bool input_type1(GRID *grid)
{
    printf("Please enter 9 lines of 9 digits (0-9).\n");
    printf("Enter 0 for an empty cell.\n");

    for(int i = 0; i < 9; i++)
    {
        char input[256];

        printf("Row %d: ", i + 1);

        if(fgets(input, sizeof(input), stdin) == NULL)
            return false;

        input[strcspn(input, "\r\n")] = '\0';

        if(strlen(input) != 9)
        {
            printf("Invalid input. Each row must contain exactly 9 digits.\n");
            return false;
        }

        for(int j = 0; j < 9; j++)
        {
            if(input[j] < '0' || input[j] > '9')
            {
                printf("Invalid input. Only digits 0-9 are allowed.\n");
                return false;
            }

            int num = input[j] - '0';

            if(num == 0)
                continue;

            if(!check_number(grid, i, j, num))
            {
                return false;
            }

            place_number(grid, i, j, num);
        }
    }

    return true;
}


// 行と列を指定して入力
bool input_type2(GRID *grid)
{
    int input_size;

    printf("Please enter the specified number of elements.\n");

    if(scanf("%d", &input_size) != 1 ||
       input_size < 0 || input_size > 81)
    {
        printf("Invalid input.\n");
        return false;
    }

    if(input_size == 0)
        return true;

    printf("Enter row, column and number. Example: 1 2 3\n");

    for(int i = 0; i < input_size; i++)
    {
        int row, col, num;

        if(scanf("%d %d %d", &row, &col, &num) != 3)
        {
            printf("Invalid input.\n");
            return false;
        }

        row--;
        col--;

        if(!check_number(grid, row, col, num))
        {
            printf("This input was ignored due to being invalid.\n");
            continue;
        }

        place_number(grid, row, col, num);
    }

    return true;
}


// 盤面の完成判定
bool is_complete(GRID *sudoku)
{
    bool ROW[9][9] = {0};
    bool COL[9][9] = {0};
    bool BLOCK[9][9] = {0};

    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            int num = sudoku->grid[i][j];

            if(num < 1 || num > 9)
                return false;

            int block = get_block(i, j);

            if(ROW[i][num - 1] ||
               COL[j][num - 1] ||
               BLOCK[block][num - 1])
                return false;

            ROW[i][num - 1] = true;
            COL[j][num - 1] = true;
            BLOCK[block][num - 1] = true;
        }
    }

    return true;
}


// 候補数字をビットマスクで取得
int get_candidates(GRID *grid, int row, int col)
{
    int mask = 0;
    int block = get_block(row, col);

    for(int n = 0; n < 9; n++)
    {
        if(!grid->ROW[row][n] &&
           !grid->COL[col][n] &&
           !grid->BLOCK[block][n])
            mask |= (1 << n);
    }

    return mask;
}


// ビットが立っている数を数える
int count_bits(int mask)
{
    int cnt = 0;

    while(mask)
    {
        cnt += mask & 1;
        mask >>= 1;
    }

    return cnt;
}


// 配列の要素をランダムに並べ替える
// Fisher-Yates shuffleを使用
void shuffle(int array[], int size)
{
    for(int i = size - 1; i > 0; i--)
    {
        // 0～iの範囲からランダムな添字を選択
        int j = rand() % (i + 1);

        // array[i]とarray[j]を交換
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}


// DFSで解を1つ求める
bool solve_sudoku(GRID *grid)
{
    if(is_complete(grid))
        return true;

    int min_candidates = 10;
    int best_row = -1;
    int best_col = -1;
    int best_mask = 0;

    // 候補が1つだけのマスを優先的に確定する
    while(true)
    {
        bool changed = false;

        min_candidates = 10;
        best_row = -1;
        best_col = -1;
        best_mask = 0;

        for(int i = 0; i < 9; i++)
        {
            for(int j = 0; j < 9; j++)
            {
                if(grid->grid[i][j] != 0)
                    continue;

                int mask = get_candidates(grid, i, j);
                int cnt = count_bits(mask);

                // 候補が存在しない場合は矛盾
                if(cnt == 0)
                    return false;

                // 候補が1つの場合は確定
                if(cnt == 1)
                {
                    int num = 1;

                    while(!(mask & (1 << (num - 1))))
                        num++;

                    place_number(grid, i, j, num);

                    changed = true;
                    break;
                }

                // MRVで候補数が最小のマスを記録
                if(cnt < min_candidates)
                {
                    min_candidates = cnt;
                    best_row = i;
                    best_col = j;
                    best_mask = mask;
                }
            }

            if(changed)
                break;
        }

        // 数字を確定した場合、盤面を再評価
        if(changed)
            continue;

        break;
    }

    // 確定処理だけで完成した場合
    if(is_complete(grid))
        return true;

    // ビットマスクから候補数字を配列に格納
    int candidates[9];
    int candidate_count = 0;

    for(int n = 1; n <= 9; n++)
    {
        if(best_mask & (1 << (n - 1)))
        {
            candidates[candidate_count] = n;
            candidate_count++;
        }
    }

    // ランダム生成のときに、同じ出力にさせないため、候補数字の順番をランダムに並べ替える
    shuffle(candidates, candidate_count);

    // シャッフルした順番で候補を試す
    for(int i = 0; i < candidate_count; i++)
    {
        int num = candidates[i];

        // 現在の盤面をコピーして仮定する
        GRID next = *grid;

        place_number(&next, best_row, best_col, num);

        // 再帰的に探索
        if(solve_sudoku(&next))
        {
            *grid = next;
            return true;
        }
    }

    // すべての候補で失敗
    return false;
}


// 盤面を表示
void grid_print(int grid[9][9])
{
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            if(j > 0)
            {
                if(j % 3 == 0)
                    printf(" | ");
                else
                    printf(" ");
            }

            printf("%d", grid[i][j]);
        }

        printf("\n");

        if(i == 2 || i == 5)
            printf("------+-------+------\n");
    }
}
