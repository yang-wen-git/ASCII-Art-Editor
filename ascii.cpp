// Author: William Marklynn/Yang Wen-li
//
// Desc: This file contains code that initially declares and initialises a
//       16x8 2D dynamuic array grid of ` characters, which the user
//       will be able to edit with swap, paint, and resize commands.
//       They can also load an existing grid via a .txt file of chars
//       into the 2D dynamic array using the load command and
//       save/overwrite using the store command.
//
//       This is done by using a struct called Grid with 4 members: width of
//       the grid, height, characters to fill the grid, and a dynamic 2D array
//       pointer array_ptr. The 2D array will be initialised in int
//       main() by going through each row of the grid and initialising an
//       array pointer of 16 chars in each row. The program then displays the
//       current grid state with the display_grid function. After which, the
//       program prompts the user for a command input e.g swap <target> <repl>
//       or paint <x> <y> fill. Using std::getline() and std::string stream
//       stream, the user's input line will be split by whitespaces into
//       the respective variables of that command in the order that they were
//       were receieved in. E.g if user types "resize 5 5 *", resize will be
//       stored to variable word in which the program can determine which
//       function to call, 5 will be assigned to w(width), 5 will be assigned
//       to h(height) and * will be assigned to fill, to replace current
//       values of Grid members width, height, and fill respectively.
//       Following completion of a command/action, the user will be prompted
//       for their next command. If user inputs an invalid command, or a bad
//       input in a part of their input, e.g paint x y values are beyond the
//       grid's dimensions, an error message and unedited grid state
//       will be outputted and user will be prompted to input another command.
//       All of this will be running until the user inputs command 'quit',
//       after which, the while loop stops and the program no longer accepts
//       additional inputs. At this point of time, function free_grid will be
//       called to deallocate the 2D array pointed by Grid member array_ptr
//       to avoid memory leaks, and the program ends.

#include <fstream>
#include <iostream>
#include <sstream>

struct Grid {
    int width = 16;  // default width value
    int height = 8;  // default height value
    char fill = '`'; // default fill char
    char **array_ptr = new char *[height];
};

void display_grid(Grid &grid);

void resize(Grid &grid, int w, int h, char fill);

void free_grid(Grid &grid);

void paint(Grid &grid, int x, int y, char fill);

void swap(Grid &grid, char target, char repl);

void load_array(Grid &grid, std::string user);

void store_array(Grid &grid, std::string user);

bool index_exists(Grid &grid, int x, int y);

int main() {

    Grid grid;
    // initialisation of dynamic 2D array pointed by grid.array_ptr
    for (int i = 0; i < grid.height; i++) {
        grid.array_ptr[i] = new char[grid.width];
    }
    // filling of indexes with fill
    for (int i = 0; i < grid.height; i++) {
        for (int j = 0; j < grid.width; j++) {
            grid.array_ptr[i][j] = grid.fill;
        }
    }

    display_grid(grid);

    std::string line;
    bool done = false;
    bool bad_input = false;
    std::cout << "Input your command: " << std::endl;
    // std::getline splits user's input and places them into respective
    // variables
    while (!done && std::getline(std::cin, line)) {
        std::stringstream stream(line);
        std::string word;
        stream >> word;
        bad_input = false;
        if (word == "quit") {
            done = true;
        } else if (word == "resize") {
            size_t width, height;
            char fill;
            if (stream >> width >> height >> fill) {
                resize(grid, width, height, fill);
            } else {
                bad_input = true;
            }
        } else if (word == "paint") {
            size_t x, y;
            char fill;
            if (stream >> x >> y >> fill) {
                if (index_exists(grid, x, y)) {
                    paint(grid, x, y, fill);

                } else {
                    bad_input = true;
                    std::cout << "X/Y values not in grid." << std::endl;
                }
            } else {
                bad_input = true;
                std::cout << "Invalid dimension(s)." << std::endl;
            }
        } else if (word == "swap") {
            char target;
            char repl;
            if (stream >> target >> repl) {
                swap(grid, target, repl);
            } else {
                bad_input = true;
            }
        } else if (word == "load") {
            std::string user_file;
            if (stream >> user_file) {
                load_array(grid, user_file);
            }
        } else if (word == "store") {
            std::string user_file;
            if (stream >> user_file) {
                store_array(grid, user_file);
            }
        } else {
            std::cout << "Invalid command. Program only accepts "
                         "paint, swap, resize, load, and store commands."
                      << std::endl;
        }
        if (bad_input || !done) {
            display_grid(grid);
            std::cout << "Input your command: " << std::endl;
        }
    }

    free_grid(grid);
    return 0;
}

// desc: displays a grid using a dynamic 2D Array
// pre: parameter must be instance of struct Grid with 4 members:
//      width, height, fill, and an array pointer array_ptr
// post: function goes through a for loop to display elements of array_ptr
//       separated by spaces in a grid
void display_grid(Grid &grid) {
    int w = grid.width;
    int h = grid.height;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            std::cout << grid.array_ptr[i][j] << ' ';
        }
        std::cout << std::endl;
    }
}

// desc: resizes grid of a dynamic 2D array, with char fill filling in
//       the new spaces if new array is wider and/or higher than the previous
// pre: parameters must be an instance of struct Grid, integer w(width),
//      integer h(height), and character fill, in that order.
// post: Dynamic 2D array previously pointed by Grid.array_ptr deallocated,
//       now pointing to the newly resized and filled dynamic 2D array.
//       Existing dimensions replaced by w, h, and fill respectively.
void resize(Grid &grid, int w, int h, char fill) {
    // array pointer temp pointing at newly allocated 2D array
    char **temp = new char *[h];
    int temp_width;
    int temp_height;

    for (int i = 0; i < h; i++) {
        // initialising of inner new array
        temp[i] = new char[w];
    }
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            // each index in new array filled with fill
            temp[i][j] = fill;
        }
    }

    // assigning temporary variables to minimum values between old and new
    // dimensions to avoid array out of bounds error
    if (grid.width < w) {
        temp_width = grid.width;
    } else {
        temp_width = w;
    }
    if (grid.height < h) {
        temp_height = grid.height;
    } else {
        temp_height = h;
    }

    // grid spaces currently filled by old array to be carried over to new
    // array
    for (int i = 0; i < temp_height; i++) {
        for (int j = 0; j < temp_width; j++) {
            temp[i][j] = grid.array_ptr[i][j];
        }
    }
    // deallocated of old array to avoid memory leak
    for (int i = 0; i < grid.height; i++) {
        delete[] grid.array_ptr[i];
    }
    delete[] grid.array_ptr;

    // replacing dimensions in grid
    grid.width = w;
    grid.height = h;
    grid.fill = fill;
    // grid.array_ptr now points to new array pointed by temp
    grid.array_ptr = temp;
    temp = nullptr;
}

// desc: frees dynamic 2D array pointed by member of struct Grid to avoid
//       memory leaks
// pre: argument grid must be instance of struct Grid
// post: Dynamic 2D array pointed by grid.array_ptr deallocated; memory
//       freed
void free_grid(Grid &grid) {
    for (int i = 0; i < grid.height; i++) {
        delete[] grid.array_ptr[i];
    }
    delete[] grid.array_ptr;
    // grid.array_ptr set to nullptr to avoid dangling pointers
    grid.array_ptr = nullptr;
}

// desc: sets element at index x at index y to character fill, thereby
//       painting the grid at coordinate x, y with fill
// pre:  grid must be instance of struct Grid, x and y must be positive
//       integers
// post: dynamic 2D array pointed to by grid.array_ptr at index x, y set to
//       fill; grid at x y coord painted with fill
void paint(Grid &grid, int x, int y, char fill) {
    // grid.array_ptr[y][x] set to fill if x and y are 0/positive intgers
    if ((x >= 0) && (y >= 0)) {
        grid.array_ptr[y][x] = fill;
    }
}

// desc: replaces every instance of character target in dynamic 2D array
//       pointed by grid.array_ptr(grid) with character repl
// pre:  grid must be instance of struct Grid
// post: instances of char target in dynamic 2D array pointed to by
//       grid.array_ptr set/replaced to char repl
void swap(Grid &grid, char target, char repl) {
    // goes through each and every element of dynamic 2D array pointed by
    // grid.array_ptr and checks if it matches target. If so, element at that
    // index to be replaced by char repl.
    for (int i = 0; i < grid.height; i++) {
        for (int j = 0; j < grid.width; j++) {
            if (grid.array_ptr[i][j] == target) {
                grid.array_ptr[i][j] = repl;
            }
        }
    }
}
// desc: loads grid in existing .txt file into dynamic 2D array pointed by
//       grid.array_ptr so that user can work with an existing grid that
//       they have worked with
// pre:  grid must be instance of struct Grid so that members can be replaced
//       by new dimensions and current pointer will point to new dynamic 2D
//       array
// post: grid from .txt loaded ino dynamic 2D array pointed by grid.array_ptr
void load_array(Grid &grid, std::string user) {
    std::ifstream input_file(user);
    std::string line;
    int rows = 0;
    int cols = 0;

    // keeps track of how many rows and cols are present in the grid
    // in the .txt file
    while (getline(input_file, line)) {
        rows++;
        if (rows == 1) {
            std::stringstream ss(line);
            char temp;
            while (ss >> temp) {
                cols++;
            }
        }
    }
    input_file.close();

    // declaration and initialisation of temporary pointer to new dynamic 2D
    // array with the number of rows and columns in the grid in the .txt file
    char **new_array_ptr = new char *[rows];
    for (int i = 0; i < rows; i++) {
        new_array_ptr[i] = new char[cols];
    }

    input_file.open(user);

    // writes each and every element in the grid of .txt file (input_file)
    // into current row and current column of respective iterations of for
    // loop of 2D dynamic array pointed by array via std::string stream ss
    int cur_row = 0;
    while (getline(input_file, line)) {
        std::stringstream ss(line);
        for (int cur_col = 0; cur_col < cols; cur_col++) {
            ss >> new_array_ptr[cur_row][cur_col];
        }
        cur_row++;
    }
    // dealloactes current dynamic 2D array pointed by grid.array_ptr to avoid
    // memory leaks and facilitate smooth transition to newly loaded array
    for (int i = 0; i < grid.height; i++) {
        delete[] grid.array_ptr[i];
    }
    delete[] grid.array_ptr;
    // overwrite of dimensions of instance grid
    grid.height = rows;
    grid.width = cols;
    // grid.array_ptr now points to newly loaded 2D dynamic array pointed by
    // new_array_ptr
    grid.array_ptr = new_array_ptr;
    input_file.close();
}

// desc: stores current state of grid/dynamic 2D array pointed by
//       grid.array_ptr into a .txt file of string user. Can also overwrite
//       existing file of string user with new grid/dynamic 2D array.
// pre:  paramter grid must be instance of struct grid with members width
//       height, fill, and 2D dynamic array pointed by member array_ptr to
//       write into .txt file with correct rows and cols depending on value of
//       grid.height and grid.weight
// post: new .txt created with current state of grid. If .txt file of name
//       user already exists, that file is overwritten with the new grid
//       state
void store_array(Grid &grid, std::string user) {
    int rows = grid.height;
    int cols = grid.width;

    std::ofstream write;
    std::string file_name(user);
    write.open(file_name.c_str());
    // writes into txt with rows of rows and columns of cols with elements
    // of grid.array_ptr at that index
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            write << grid.array_ptr[i][j];
        }
        write << std::endl;
    }
    write.close();
}

// desc: checks if index x and y exists in dynamic 2D array pointed by
//       grid.array_ptr. Returns true if exists, returns false otherwise.
//       Works in conjunction with paint function
// pre:  grid must be instance of struct Grid, in order to check if
//       grid.height is greater than or equal to x and grid.width is
//       greater than or equal to y
// post: returns true/false depending of whether index
//       x and y exists in dynamic 2D array pointed by grid.array_ptr
bool index_exists(Grid &grid, int x, int y) {
    return (x >= 0 && x < grid.width && y >= 0 && y < grid.height);
}
