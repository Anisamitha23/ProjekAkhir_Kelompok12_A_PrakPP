#include <ncurses.h>
#include <unistd.h>  
#include <cstdlib>   
#include <ctime>     

using namespace std;

const int WIDTH = 40;  
const int HEIGHT = 20; 
int currentDelay = 100000; 

bool gameOver;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;
enum eDirecton { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirecton dir;

void Setup() {
    initscr();
    clear();
    noecho();
    cbreak();
    curs_set(0); 
    keypad(stdscr, TRUE); 
    nodelay(stdscr, TRUE); 

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_GREEN, COLOR_BLACK);
        init_pair(2, COLOR_RED, COLOR_BLACK);
        init_pair(3, COLOR_CYAN, COLOR_BLUE); 
        init_pair(4, COLOR_YELLOW, COLOR_BLACK);
        init_pair(5, COLOR_WHITE, COLOR_BLACK);
    }

    srand(time(0));
    gameOver = false;
    dir = STOP;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    fruitX = (rand() % (WIDTH - 2)) + 1; 
    fruitY = (rand() % (HEIGHT - 2)) + 1;
    score = 0;
    nTail = 0;
    currentDelay = 100000; 
}

void DrawBorderBlock() {
    attron(COLOR_PAIR(3)); 

    for(int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, ACS_CKBOARD);        
        mvaddch(HEIGHT-1, i, ACS_CKBOARD); 
    }

    for(int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, ACS_CKBOARD);        
        mvaddch(i, WIDTH-1, ACS_CKBOARD);  
    }

    attroff(COLOR_PAIR(3)); 
}

void Draw() {
    erase(); 

    DrawBorderBlock();

    attron(COLOR_PAIR(2) | A_BOLD); 
    mvaddch(fruitY, fruitX, ACS_DIAMOND); 
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(1) | A_BOLD); 
    mvaddch(y, x, '@'); 
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(COLOR_PAIR(1));
    for (int k = 0; k < nTail; k++) {
        mvaddch(tailY[k], tailX[k], 'o'); 
    }
    attroff(COLOR_PAIR(1));

    attron(COLOR_PAIR(4)); 
    mvprintw(HEIGHT, 2, "SCORE: %d", score);
    mvprintw(HEIGHT, WIDTH - 15, "Speed: %d", (110000 - currentDelay)/1000); 
    mvprintw(HEIGHT + 1, 2, "Control: WASD / Arrow Keys | [X] Quit");
    attroff(COLOR_PAIR(4));

    refresh(); 
}

void Input() {
    int ch = getch();
    switch (ch) {
        case 'a': case 'A': case KEY_LEFT:
            if(dir != RIGHT) dir = LEFT; break;
        case 'd': case 'D': case KEY_RIGHT:
            if(dir != LEFT) dir = RIGHT; break;
        case 'w': case 'W': case KEY_UP:
            if(dir != DOWN) dir = UP; break;
        case 's': case 'S': case KEY_DOWN:
            if(dir != UP) dir = DOWN; break;
        case 'x': case 'X': 
            gameOver = true; break;
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }

    if (x >= WIDTH-1 || x <= 0 || y >= HEIGHT-1 || y <= 0)
        gameOver = true;

    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    if (x == fruitX && y == fruitY) {
        score += 10;
        
        if(currentDelay > 20000) currentDelay -= 2000; 

        bool validSpawn = false;
        while(!validSpawn) {
            fruitX = (rand() % (WIDTH - 2)) + 1;
            fruitY = (rand() % (HEIGHT - 2)) + 1;
            validSpawn = true;
            for(int i=0; i<nTail; i++) {
                if(tailX[i] == fruitX && tailY[i] == fruitY) validSpawn = false;
            }
        }
        nTail++;
    }
}

int main() {
    Setup();
    
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        usleep(currentDelay); 
    }
    
    nodelay(stdscr, FALSE); 
    
    int midY = HEIGHT/2;
    int midX = WIDTH/2;
    
    attron(COLOR_PAIR(2) | A_BOLD); 
    mvprintw(midY - 2, midX - 5, "GAME OVER");
    attroff(COLOR_PAIR(2) | A_BOLD);
    
    attron(COLOR_PAIR(5)); 
    mvprintw(midY, midX - 6, "Final Score: %d", score);
    mvprintw(midY + 2, midX - 10, "Press any key to exit...");
    attroff(COLOR_PAIR(5));
    
    refresh();
    getch(); 

    endwin();
    return 0;
}