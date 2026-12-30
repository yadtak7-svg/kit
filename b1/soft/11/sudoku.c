#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define SIZE 9

// 数独の盤面を管理する
typedef struct
{
    int grid[SIZE][SIZE];
    // ビット(num - 1)が立っていれば、その数字は使用済み
    int row[SIZE];
    int col[SIZE];
    int block[SIZE];
} GRID;


// 関数のプロトタイプ宣言
int get_block(int x, int y);

bool check_number(GRID *grid, int row, int col, int num);
void place_number(GRID *grid, int row, int col, int num);
void remove_number(GRID *grid, int row, int col);

bool input_type1(GRID *grid);
bool input_type2(GRID *grid);

bool is_complete(GRID *sudoku);

int get_candidates(GRID *grid, int row, int col);
int count_bits(int mask);
void shuffle(int array[], int size);

bool fixed_number(GRID *grid);
bool get_candidate(GRID *grid, int *candidates, int *candidate_count, int *best_row, int *best_col);
bool solve_sudoku(GRID *grid);
int count_solutions(GRID grid, int limit);
GRID make_sudoku_problem(GRID *grid);
void play_sudoku(void);

void grid_print(int grid[SIZE][SIZE]);
void clear_screen(void);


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
    printf("If you want to generate a sudoku puzzle, please enter 3.\n");
    printf("If you want to play Sudoku, please enter 4.\n");

    if(scanf("%d", &command_type) != 1 ||
        command_type < 0 || command_type > 4)
    {
        printf("Invalid input.\n");
        return 1;
    }

    // scanfで残った改行文字を読み飛ばす
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF);

    if(command_type == 1 && !input_type1(&Grid))
    {
        printf("Invalid puzzle input.\n");
        return 1;
    }

    if(command_type == 2 && !input_type2(&Grid))
    {
        printf("Invalid puzzle input.\n");
        return 1;
    }

    if(command_type == 3)
    {
        solve_sudoku(&Grid);
        Grid = make_sudoku_problem(&Grid);
        grid_print(Grid.grid);

        return 0;
    }

    if(command_type == 4) 
    {
        play_sudoku();
        return 0;
    }

    // 手入力の問題は、解が複数あれば知らせる
    if((command_type == 1 || command_type == 2) &&
       count_solutions(Grid, 2) > 1)
    {
        printf("\nThis puzzle has multiple solutions. Showing one of them.\n");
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


// マス目の行と列をもとに、ブロックの番号を取得
int get_block(int x, int y)
{
    return (x / 3) * 3 + (y / 3);
}


// 数字が配置可能か判定
bool check_number(GRID *grid, int row, int col, int num)
{
    if(row < 0 || row >= SIZE ||
       col < 0 || col >= SIZE ||
       num < 1 || num > SIZE)
        return false;

    if(grid->grid[row][col] != 0)
        return false;

    return (get_candidates(grid, row, col) & (1 << (num - 1))) != 0;
}


// 数字を配置し、GRIDを更新
void place_number(GRID *grid, int row, int col, int num)
{
    int block = get_block(row, col);

    grid->grid[row][col] = num;
    grid->row[row] |= 1 << (num - 1);
    grid->col[col] |= 1 << (num - 1);
    grid->block[block] |= 1 << (num - 1);
}


// 数字を削除し、GRIDを更新
void remove_number(GRID *grid, int row, int col)
{
    int num = grid->grid[row][col];
    int block = get_block(row, col);

    if(num == 0)
        return;

    grid->grid[row][col] = 0;
    grid->row[row] &= ~(1 << (num - 1));
    grid->col[col] &= ~(1 << (num - 1));
    grid->block[block] &= ~(1 << (num - 1));
}


// すべての要素を0～9に対応させて入力
bool input_type1(GRID *grid)
{
    printf("Please enter 9 lines of 9 digits (0-9).\n");
    printf("Enter 0 for an empty cell.\n");

    for(int i = 0; i < SIZE; i++)
    {
        char input[256];

        if(fgets(input, sizeof(input), stdin) == NULL)
            return false;

        input[strcspn(input, "\r\n")] = '\0';

        if(strlen(input) != SIZE)
        {
            printf("Invalid input. Each row must contain exactly 9 digits.\n");
            return false;
        }

        for(int j = 0; j < SIZE; j++)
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
       input_size < 0 || input_size > SIZE * SIZE)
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
            printf("Invalid entry: %d %d %d\n", row + 1, col + 1, num);
            return false;
        }

        place_number(grid, row, col, num);
    }

    return true;
}


// 数独の完成判定
bool is_complete(GRID *grid)
{
    bool ROW[SIZE][SIZE] = {0};
    bool COL[SIZE][SIZE] = {0};
    bool BLOCK[SIZE][SIZE] = {0};

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            int num = grid->grid[i][j];

            if(num < 1 || num > SIZE)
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
    return ~(grid->row[row] | grid->col[col] | grid->block[get_block(row, col)]) & 0x1FF;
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


// 候補が1つのマスを繰り返し確定する
// 矛盾が発生した場合はfalseを返す
bool fixed_number(GRID *grid)
{
    while(true)
    {
        bool changed = false;

        for(int i = 0; i < SIZE; i++)
        {
            for(int j = 0; j < SIZE; j++)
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
                }
            }
        }

        // 新たに確定できるマスがなければ終了
        if(!changed)
            break;
    }

    return true;
}


// MRVによって候補数が最小のマスを選び、候補数字を配列に格納
// 候補を取得できた場合はtrue、取得できない場合はfalse
bool get_candidate(GRID *grid, int *candidates, int *candidate_count, int *best_row, int *best_col)
{
    int min_candidates = SIZE + 1;

    *candidate_count = 0;
    *best_row = -1;
    *best_col = -1;

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(grid->grid[i][j] != 0)
                continue;

            int mask = get_candidates(grid, i, j);
            int cnt = count_bits(mask);

            // 候補が存在しない場合は矛盾
            if(cnt == 0)
                return false;

            // 候補数が最小のマスを記録
            if(cnt < min_candidates)
            {
                min_candidates = cnt;
                *best_row = i;
                *best_col = j;

                *candidate_count = 0;

                // ビットマスクから候補数字を配列に格納
                for(int n = 1; n <= SIZE; n++)
                {
                    if(mask & (1 << (n - 1)))
                        candidates[(*candidate_count)++] = n;
                }
            }
        }
    }

    // 空きマスが存在しなかった場合
    return (*best_row != -1);
}


// DFSで解を1つ求める
bool solve_sudoku(GRID *grid)
{
    // 候補が1つのマスを繰り返し確定
    if(!fixed_number(grid))
        return false;

    // 確定処理だけで完成した場合
    if(is_complete(grid))
        return true;

    // MRVによって候補数字と対象マスを取得
    int candidates[SIZE];
    int candidate_count;
    int best_row, best_col;

    if(!get_candidate(grid, candidates, &candidate_count, &best_row, &best_col))
        return false;

    // 候補数字の順番をランダムに並べ替える
    shuffle(candidates, candidate_count);

    for(int i = 0; i < candidate_count; i++)
    {
        // 現在の盤面をコピーして仮定する
        GRID next = *grid;

        place_number(&next, best_row, best_col, candidates[i]);

        if(solve_sudoku(&next))
        {
            *grid = next;
            return true;
        }
    }

    return false;
}


// 解の個数を最大limit個まで数える
// gridは値渡しなので、呼び出し元の盤面は変化しない
int count_solutions(GRID grid, int limit)
{
    if(!fixed_number(&grid))
        return 0;

    if(is_complete(&grid))
        return 1;

    int candidates[SIZE];
    int candidate_count;
    int row, col;

    if(!get_candidate(&grid, candidates, &candidate_count, &row, &col))
        return 0;

    int total = 0;

    for(int i = 0; i < candidate_count && total < limit; i++)
    {
        GRID next = grid;

        place_number(&next, row, col, candidates[i]);
        total += count_solutions(next, limit - total);
    }

    return total;
}


// 完成済みの数独をもとに、空白を含む数独を作成する
GRID make_sudoku_problem(GRID *grid)
{
    GRID return_grid = *grid;

    // 完成済みの数独でなければ、そのまま返す
    if(!is_complete(&return_grid))
        return return_grid;

    // 全マスの位置を配列に格納
    int positions[SIZE * SIZE];

    for(int i = 0; i < SIZE * SIZE; i++)
        positions[i] = i;

    // 削除するマスの順番をランダムにする
    shuffle(positions, SIZE * SIZE);

    // 各マスについて削除できるか試す
    for(int i = 0; i < SIZE * SIZE; i++)
    {
        int row = positions[i] / SIZE;
        int col = positions[i] % SIZE;

        // 現在の盤面をコピー
        GRID tmp = return_grid;

        // コピーした盤面から数字を削除
        remove_number(&tmp, row, col);

        // 解が1つだけなら、実際の盤面からも削除
        if(count_solutions(tmp, 2) == 1)
        {
            remove_number(&return_grid, row, col);
        }
    }

    return return_grid;
}

void play_sudoku(void)
{
    int life = 3;
    char message[100] = "";

    GRID answer = {0};

    if(!solve_sudoku(&answer))
    {
        printf("Failed to generate Sudoku.\n");
        return;
    }

    GRID problem = make_sudoku_problem(&answer);

    while(life > 0)
    {
        clear_screen();

        printf("Your life is %d\n\n", life);
        grid_print(problem.grid);

        printf("\n%s\n", message);

        if(is_complete(&problem))
        {
            printf("Congratulations!\n");
            return;
        }

        int row, col, num;

        printf("\nEnter row, column and number: ");

        if(scanf("%d %d %d", &row, &col, &num) != 3)
        {
            printf("Invalid input.\n");
            return;
        }

        if(row < 1 || row > SIZE ||
           col < 1 || col > SIZE ||
           num < 1 || num > SIZE)
        {
            strcpy(message, "Invalid number.");
            continue;
        }

        row--;
        col--;

        if(problem.grid[row][col] != 0)
        {
            strcpy(message, "You have already placed a number here.");
        }
        else if(answer.grid[row][col] != num)
        {
            strcpy(message, "Incorrect answer.");
            life--;
        }
        else
        {
            place_number(&problem, row, col, num);
            strcpy(message, "Correct!");
        }
    }

    clear_screen();

    printf("Game Over!\n\n");

    printf("Your Sudoku:\n");
    grid_print(problem.grid);

    printf("\nCorrect answer:\n");
    grid_print(answer.grid);
}


// 盤面を表示
void grid_print(int grid[SIZE][SIZE])
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(j > 0)
            {
                if(j % 3 == 0)
                    //printf(" | ");
                else
                    //printf(" ");
            }

            printf("%d", grid[i][j]);
        }

        printf("\n");

        if(i == 2 || i == 5)
            //printf("------+-------+------\n");
    }
}

void clear_screen(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}