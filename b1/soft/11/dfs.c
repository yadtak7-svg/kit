bool get_candidate(GRID *grid, int *candidate[COL_SIZE], int *candidate, int *row, int *col) 
{
    int tmp_candidate = COL_SIZE + 1;
    int tmp_row = ROW_SIZE + 1;
    int tmp_col = COL_SIZE + 1;

    
    for(int i = 0; i < ROW_SIZE; i++) 
    {
        for(int j = 0; j < COL_SIZE; j++) 
        {
            for(int k = 1; )
        }
    }
}


bool solve_sudoku(GRID *grid)
{
    //完成済みか評価
    if(is_complete(grid))
        return true;

    //確定処理
    fixed_number(grid);

    //再評価
    if(is_complete(grid))
        return true;

    // ビットマスクから候補数字を配列に格納
    int candidates[COL_SIZE];
    int candidate_cnt = 0;
    int row, col;

    if(!get_candidate(candidates, &candidate_cnt, &row, &col))
    {
        return false;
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

void fixed_number(GRID *grid) 
{
    if(is_complete(grid)) return;

    int min_candidates = COL_SIZE + 1;
    int best_row = -1;
    int best_col = -1;
    int best_mask = 0;

    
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

}


