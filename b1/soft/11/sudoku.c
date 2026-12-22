#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROW_SIZE 9
#define COL_SIZE 9

//数独の盤面を管理する
typedef struct
{
    int grid[ROW_SIZE][COL_SIZE];
    bool ROW[ROW_SIZE][COL_SIZE];
    bool COL[COL_SIZE][ROW_SIZE];
    bool BLOCK[ROW_SIZE][COL_SIZE];
} GRID;

//count_sudoku_solutionで用いる
int solution_count = 0;
GRID one_answer;


// 関数のプロトタイプ宣言
int get_block(int x, int y);

bool check_number(GRID *grid, int row, int col, int num);
void place_number(GRID *grid, int row, int col, int num);
void remove_number(GRID *grid, int row, int col);

bool input_type1(GRID *grid);
bool input_type2(GRID *grid);

bool is_complete(GRID *sudoku);
bool is_equal(const GRID *first_grid, const GRID *second_grid);

int get_candidates(GRID *grid, int row, int col);
int count_bits(int mask);
void shuffle(int array[], int size);

bool solve_sudoku(GRID *grid);

void count_sudoku_solution(GRID *grid);
GRID make_sudoku_problem(GRID *grid);

void grid_print(int grid[ROW_SIZE][COL_SIZE]);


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
    printf("If you want to solve sudoku problem, please enter 3.\n");

    if(scanf("%d", &command_type) != 1 ||
       command_type < 0 || command_type > 3)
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

    if(command_type == 3) 
    {
        solve_sudoku(&Grid);
        Grid = make_sudoku_problem(&Grid);
        grid_print(Grid.grid);

        return 0;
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
    if(row < 0 || row >= ROW_SIZE ||
       col < 0 || col >= COL_SIZE ||
       num < 1 || num > COL_SIZE)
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


// 数字を配置し、GRIDを更新
void place_number(GRID *grid, int row, int col, int num)
{
    int block = get_block(row, col);

    grid->grid[row][col] = num;
    grid->ROW[row][num - 1] = true;
    grid->COL[col][num - 1] = true;
    grid->BLOCK[block][num - 1] = true;
}


// 数字を削除し、GRIDを更新
void remove_number(GRID *grid, int row, int col)
{
    int num = grid->grid[row][col];
    int block = get_block(row, col);

    if(num == 0)
        return;

    grid->grid[row][col] = 0;
    grid->ROW[row][num - 1] = false;
    grid->COL[col][num - 1] = false;
    grid->BLOCK[block][num - 1] = false;
}


// すべての要素を0～9に対応させて入力
bool input_type1(GRID *grid)
{
    printf("Please enter 9 lines of 9 digits (0-9).\n");
    printf("Enter 0 for an empty cell.\n");

    for(int i = 0; i < ROW_SIZE; i++)
    {
        char input[256];

        if(fgets(input, sizeof(input), stdin) == NULL)
            return false;

        input[strcspn(input, "\r\n")] = '\0';

        if(strlen(input) != COL_SIZE)
        {
            printf("Invalid input. Each row must contain exactly 9 digits.\n");
            return false;
        }

        for(int j = 0; j < COL_SIZE; j++)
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
       input_size < 0 || input_size > ROW_SIZE * COL_SIZE)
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


// 数独の完成判定
bool is_complete(GRID *grid)
{
    bool ROW[ROW_SIZE][COL_SIZE] = {0};
    bool COL[COL_SIZE][ROW_SIZE] = {0};
    bool BLOCK[ROW_SIZE][COL_SIZE] = {0};

    for(int i = 0; i < ROW_SIZE; i++)
    {
        for(int j = 0; j < COL_SIZE; j++)
        {
            int num = grid->grid[i][j];

            if(num < 1 || num > COL_SIZE)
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


// GRIDの等価比較
bool is_equal(const GRID *first_grid, const GRID *second_grid)
{
    for(int i = 0; i < ROW_SIZE; i++)
    {
        for(int j = 0; j < COL_SIZE; j++)
        {
            if(first_grid->grid[i][j] != second_grid->grid[i][j])
                return false;
        }
    }

    return true;
}

// 候補数字をビットマスクで取得
int get_candidates(GRID *grid, int row, int col)
{
    int mask = 0;
    int block = get_block(row, col);

    for(int n = 0; n < COL_SIZE; n++)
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

    int min_candidates = COL_SIZE + 1;
    int best_row = -1;
    int best_col = -1;
    int best_mask = 0;

    // 候補が1つだけのマスを優先的に確定する
    while(true)
    {
        bool changed = false;

        min_candidates = COL_SIZE + 1;
        best_row = -1;
        best_col = -1;
        best_mask = 0;

        for(int i = 0; i < ROW_SIZE; i++)
        {
            for(int j = 0; j < COL_SIZE; j++)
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
    int candidates[COL_SIZE];
    int candidate_count = 0;

    for(int n = 1; n <= COL_SIZE; n++)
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


// 盤面から作れる解の個数を最大2個まで求める
void count_sudoku_solution(GRID *grid)
{
    // 異なる2つの解が見つかっていれば終了
    if(solution_count >= 2)
        return;

    // すでに完成している場合
    if(is_complete(grid))
    {
        if(solution_count == 0)
        {
            one_answer = *grid;
            solution_count = 1;
        }
        else if(!is_equal(&one_answer, grid))
        {
            solution_count = 2;
        }

        return;
    }

    int min_candidates;
    int best_row;
    int best_col;
    int best_mask;

    // 候補が1つのマスを優先的に確定する
    while(true)
    {
        bool changed = false;

        min_candidates = COL_SIZE + 1;
        best_row = -1;
        best_col = -1;
        best_mask = 0;

        for(int i = 0; i < ROW_SIZE; i++)
        {
            for(int j = 0; j < COL_SIZE; j++)
            {
                if(grid->grid[i][j] != 0)
                    continue;

                int mask = get_candidates(grid, i, j);
                int cnt = count_bits(mask);

                // 候補が存在しない場合
                if(cnt == 0)
                    return;

                // 候補が1つの場合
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

        if(changed)
            continue;

        break;
    }

    // 強制確定だけで完成した場合
    if(is_complete(grid))
    {
        if(solution_count == 0)
        {
            one_answer = *grid;
            solution_count = 1;
        }
        else if(!is_equal(&one_answer, grid))
        {
            solution_count = 2;
        }

        return;
    }

    // 候補数字を配列に格納
    int candidates[COL_SIZE];
    int candidate_count = 0;

    for(int n = 1; n <= COL_SIZE; n++)
    {
        if(best_mask & (1 << (n - 1)))
            candidates[candidate_count++] = n;
    }

    // 候補をシャッフル
    shuffle(candidates, candidate_count);

    // DFS
    for(int i = 0; i < candidate_count; i++)
    {
        if(solution_count >= 2)
            return;

        GRID next = *grid;

        place_number(&next, best_row, best_col, candidates[i]);

        count_sudoku_solution(&next);
    }
}


// 完成済みの数独をもとに、空白を含む数独を作成する
GRID make_sudoku_problem(GRID *grid)
{
    GRID return_grid = *grid;

    // 完成済みの数独でなければ、そのまま返す
    if(!is_complete(&return_grid))
        return return_grid;

    // 全マスの位置を配列に格納
    int positions[ROW_SIZE * COL_SIZE];

    for(int i = 0; i < ROW_SIZE * COL_SIZE; i++)
        positions[i] = i;

    // 削除するマスの順番をランダムにする
    shuffle(positions, ROW_SIZE * COL_SIZE);

    // 各マスについて削除できるか試す
    for(int i = 0; i < ROW_SIZE * COL_SIZE; i++)
    {
        int row = positions[i] / COL_SIZE;
        int col = positions[i] % COL_SIZE;

        // 現在の盤面をコピー
        GRID tmp = return_grid;

        // コピーした盤面から数字を削除
        remove_number(&tmp, row, col);

        // 解の個数を数えるため初期化
        solution_count = 0;

        // 解の個数を最大2個まで調べる
        count_sudoku_solution(&tmp);

        // 解が1つだけなら、実際の盤面からも削除
        if(solution_count == 1)
        {
            remove_number(&return_grid, row, col);
        }
    }

    return return_grid;
}
    

// 盤面を表示
void grid_print(int grid[ROW_SIZE][COL_SIZE])
{
    for(int i = 0; i < ROW_SIZE; i++)
    {
        for(int j = 0; j < COL_SIZE; j++)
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