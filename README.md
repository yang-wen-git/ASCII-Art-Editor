# ASCII-Art-Editor
You can create a fun ASCII Art using this ASCII Art Editor program developed using C++!
Features include: paiting, resizing, swapping, saving, loading 
Instructions Manual:
1. To run, type ./ascii
2. A default 16x8 grid of ` characters will be displayed
3. To paint, you can type 'paint', followed by the x and y coordinates and then the character you want to fill it with. E.g "paint 0 0 > " replaces ` with > at coordinate 0,0
4. To swap every instance of a character, type 'swap' followed by the character you want to replace and then the character you want to replace it with. E.g "swap = X" replaces every instance of = with X
5. To resize, type 'resize', followed by the new width and height and the character you want to fill the new grid with. E.g "resize 4 4 \" resizes the current grid to a 4x4 grid of \ characters
6. To save the current grid to the current directory, type "store" followed by the filename. E.g "store grid.txt" stores the current grid to a current directory file "grid.txt". If the file does not exists, a new one will be written
7. To load an existing grid to the program, type "load" followed by the filename. E.g "load grid.txt" will load the grid from grid.txt into the program
8. To quit the program, type "quit"
