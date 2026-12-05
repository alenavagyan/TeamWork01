
#include <unistd.h>

int grid[4][4];
int visibility_clues[16];

void print_error(void)
{
    write(1, "Error\n", 6);
}

int parse_input(char *input)
{
    int clue_index;

    clue_index = 0;
    while (clue_index < 16)
    {
        if (input[0] < '1' || input[0] > '4')
            return (0);
        visibility_clues[clue_index] = input[0] - '0';
        input++;
        clue_index++;
        if (clue_index < 16)
        {
            if (*input != ' ')
                return (0);
            input++;
        }
    }
    if (*input != '\0')
        return (0);
    return (1);
}

int is_number_available(int current_row,
        int current_column, int building_height)
{
    int index;

    index = 0;
    while (index < 4)
    {
        if (grid[current_row][index] == building_height)
            return (0);
        if (grid[index][current_column] == building_height)
            return (0);
        index++;
    }
    return (1);
}

int count_visible_buildings(int starting_row,
        int starting_column, int row_step, int column_step)
{
    int visible_buildings_count;
    int tallest_building_seen;
    int current_row;
    int current_column;
    int step;

    visible_buildings_count = 0;
    tallest_building_seen = 0;
    step = 0;
    while (step < 4)
    {
        current_row = starting_row + step * row_step;
        current_column = starting_column + step * column_step;
        if (grid[current_row][current_column] > tallest_building_seen)
        {
            tallest_building_seen = grid[current_row][current_column];
            visible_buildings_count++;
        }
        step++;
    }
    return (visible_buildings_count);
}

int is_grid_valid(void)
{
    int index;

    index = 0;
    while (index < 4)
    {
        if (count_visible_buildings(index, 0, 0, 1)
                != visibility_clues[8 + index])
            return (0);
        if (count_visible_buildings(index, 3, 0, -1)
                != visibility_clues[12 + index])
            return (0);
        if (count_visible_buildings(0, index, 1, 0)
                != visibility_clues[index])
            return (0);
        if (count_visible_buildings(3, index, -1, 0)
                != visibility_clues[4 + index])
            return (0);
        index++;
    }
    return (1);
}

int solve_grid(int cell_index)
{
    int current_row;
    int current_column;
    int building_height;

    if (cell_index == 16)
        return (is_grid_valid());
    current_row = cell_index / 4;
    current_column = cell_index % 4;
    building_height = 1;
    while (building_height <= 4)
    {
        if (is_number_available(current_row,
                current_column, building_height))
        {
            grid[current_row][current_column] = building_height;
            if (solve_grid(cell_index + 1))
                return (1);
            grid[current_row][current_column] = 0;
        }
        building_height++;
    }
    return (0);
}

void print_grid(void)
{
    int current_row;
    int current_column;
    char output_character;

    current_row = 0;
    while (current_row < 4)
    {
        current_column = 0;
        while (current_column < 4)
        {
            output_character = grid[current_row][current_column] + '0';
            write(1, &output_character, 1);
            if (current_column < 3)
                write(1, " ", 1);
            current_column++;
        }
        write(1, "\n", 1);
        current_row++;
    }
}

int main(int argument_count, char **argument_values)
{
    int row;
    int column;

    if (argument_count != 2)
    {
        print_error();
        return (1);
    }
    if (!parse_input(argument_values[1]))
    {
        print_error();
        return (1);
    }
    row = 0;
    while (row < 4)
    {
        column = 0;
        while (column < 4)
        {
            grid[row][column] = 0;
            column++;
        }
        row++;
    }
    if (solve_grid(0))
        print_grid();
    else
        print_error();
    return (0);
}
