#pragma once
#include "raylib.h"
#include "rcamera.h"

class BackgroundRenderer
{
private:
    const int screenWidth;
    const int screenHeight;
    const int boardSize;
    const int tileSize;
    Color darkTile;
    Color lightTile;

public:
    BackgroundRenderer(int width, int height)
        : screenWidth(width), screenHeight(height),
        boardSize(8), tileSize(width / boardSize),
        darkTile(DARKBROWN), lightTile(BEIGE)
    {
    }

    void Draw()
    {
        for (int row = 0; row < boardSize; row++)
        {
            for (int col = 0; col < boardSize; col++)
            {
                // Determine tile color (alternating pattern)
                Color color = ((row + col) % 2 == 0) ? lightTile : darkTile;
                // Draw the tile
                DrawRectangle(col * tileSize, row * tileSize, tileSize, tileSize, color);
                // Draw checkers pieces if on dark tiles in the first three and last three rows
                if (((row + col) % 2 != 0) && (row < 3 || row > 4))
                {
                    Color pieceColor = (row < 3) ? RED : BLUE;
                    DrawCircle(
                        col * tileSize + tileSize / 2,
                        row * tileSize + tileSize / 2,
                        tileSize / 2 - 5,
                        pieceColor
                    );
                }
            }
        }
    }
};