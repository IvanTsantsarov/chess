#ifndef CHESSDEFINES_H
#define CHESSDEFINES_H

#define CHESS_SIDE_SQUARES 8
#define CHESS_ALL_SQUARES (CHESS_SIDE_SQUARES*CHESS_SIDE_SQUARES)

#define CHESS_FIGURES_TEAMS 2
#define CHESS_FIGURES_TEAM_COUNT (CHESS_SIDE_SQUARES * 2)
#define CHESS_FIGURES_COUNT (CHESS_FIGURES_TEAM_COUNT * CHESS_FIGURES_TEAMS)

#define Z_TOP 100
#define Z_BOTTOM 10
#define Z_MIDDLE 50
#define Z_MIDDLE_UP 60
#define Z_STATUS 65
#define Z_FIGURE 70
#define Z_FIGURE_UP 80

typedef enum FigureRole{
    King = 0,
    Queen = 1,
    Rook = 2,
    Bishop = 3,
    Knight = 4,
    Pawn = 5
}FigureRole;


#endif // CHESSDEFINES_H
