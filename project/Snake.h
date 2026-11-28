#pragma once

#include <raylib.h>
#include <raymath.h>

#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>

using namespace std;

#define TILE_SIZE 64
#define TILES_PER_SECOND 5.0f

struct Piece
{
	Vector2 position;
	Vector2 size = Vector2{ TILE_SIZE, TILE_SIZE };
	Color color;

	void Draw()
	{
		DrawRectangleV(position, size, color);
	}
};

class Snake;

class SnakeAI
{
public:
	vector<Piece*> tilesInPath;
	void CreatePath(Snake* game);
	void DeletePath();
};

class Snake
{
public:

	static const int screenWidth = 800;
	static const int screenHeight = 600;

	Vector2 gridGap = Vector2{ screenWidth % TILE_SIZE, screenHeight % TILE_SIZE };
	Vector2 indexMax = Vector2{ screenWidth / TILE_SIZE - 1, screenHeight / TILE_SIZE - 1 };

	Vector2 min = Vector2{ gridGap.x / 2, gridGap.y / 2 };
	Vector2 max = Vector2{ screenWidth - min.x, screenHeight - min.y };

	vector<vector<Piece>> grid;

	vector<Piece*> body;
	Piece* fruit;

	SnakeAI aiController;

	Piece* GetRandomEmptyTile();
	Piece* GetTileFromIndex(Vector2 index);
	Vector2 GetIndexFromTile(Piece* piece);

	float timeSinceLastMove = 0;
	Vector2 direction = { 0, 0 };

	bool debugEnabled = false;

	void Main();
	void Start();
	void Update();

	void RestartGame();

	bool MovePlayer();
	bool ValidInputPlayer(Vector2 newDirection);
};