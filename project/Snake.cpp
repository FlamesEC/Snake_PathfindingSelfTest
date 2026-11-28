#include "Snake.h"

Piece* Snake::GetRandomEmptyTile()
{
	vector<Piece*> gPtrs;

	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
			gPtrs.push_back(&grid[i][j]);

	for (Piece* p : body)
		gPtrs.erase(
			std::remove(gPtrs.begin(), gPtrs.end(), p),
			gPtrs.end()
		);

	if (fruit != nullptr)
		gPtrs.erase(
			std::remove(gPtrs.begin(), gPtrs.end(), fruit),
			gPtrs.end()
		);

	if (gPtrs.empty())
		return nullptr;

	return gPtrs[GetRandomValue(0, (int)gPtrs.size() - 1)];
}

Piece* Snake::GetTileFromIndex(Vector2 index)
{
	if (index.x < 0 || index.y < 0 || index.x >= screenWidth / TILE_SIZE || index.y >= screenHeight / TILE_SIZE)
		return nullptr;

	return &grid[index.x][index.y];
}

Vector2 Snake::GetIndexFromTile(Piece* piece)
{
	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
			if (&grid[i][j] == piece)
				return { (float)i, (float)j };

	return Vector2{-1, -1};
}

void Snake::Main()
{
	InitWindow(screenWidth, screenHeight, "SNAKE");
	SetTargetFPS(60);

	Start();

	while (!WindowShouldClose())
	{
		ClearBackground(BLACK);
		BeginDrawing();

		Update();

		EndDrawing();
	}
}

void Snake::Start()
{
	for (int i = 0; i < screenWidth / TILE_SIZE; i++)
	{
		grid.push_back(std::vector<Piece>());

		for (int j = 0; j < screenHeight / TILE_SIZE; j++)
			grid[i].push_back(Piece{Vector2{min.x + i * TILE_SIZE, min.y + j * TILE_SIZE}, Vector2{TILE_SIZE, TILE_SIZE}, (i + j) % 2 == 0 ? GRAY : LIGHTGRAY});
	}

	aiController = SnakeAI();
	aiController.tilesInPath = std::vector<Piece*>();

	RestartGame();
}

void Snake::Update()
{
	if (IsKeyPressed(KEY_SPACE))
		debugEnabled = !debugEnabled;

	Vector2 currentDirection = direction;
	if (IsKeyPressed(KEY_W)) direction = { 0, -1 };
	if (IsKeyPressed(KEY_S)) direction = { 0, 1 };
	if (IsKeyPressed(KEY_D)) direction = { 1, 0 };
	if (IsKeyPressed(KEY_A)) direction = { -1, 0 };

	if (currentDirection != direction && !ValidInputPlayer(direction)) direction = currentDirection;

	if (!(direction.x == 0 && direction.y == 0))
	{
		timeSinceLastMove += GetFrameTime();
		
		while (timeSinceLastMove >= 1.0f / TILES_PER_SECOND)
		{
			if (!MovePlayer())
			{
				RestartGame();
				break;
			}

			timeSinceLastMove -= 1.0f / TILES_PER_SECOND;
		}
	}

	for (vector<Piece>& v : grid)
		for (Piece& p : v)
			p.Draw();

	for (Piece*& p : body)
	{
		Color oldBodyColor = p->color;
		p->color = p == body[0] ? GREEN : DARKGREEN;
		p->Draw();
		p->color = oldBodyColor;
	}

	Color oldFruitColor = fruit->color;
	fruit->color = GOLD;
	fruit->Draw();
	fruit->color = oldFruitColor;

	if (!debugEnabled)
		return;

	for (int i = 0; i < aiController.tilesInPath.size() - 1; i++)
		DrawLineV(aiController.tilesInPath[i]->position + Vector2{ TILE_SIZE / 2, TILE_SIZE / 2 }, aiController.tilesInPath[i + 1]->position + Vector2{ TILE_SIZE / 2, TILE_SIZE / 2 }, RED);
}

void Snake::RestartGame()
{
	body.clear();
	fruit = nullptr;

	Piece* head = GetRandomEmptyTile();
	body.push_back(head);

	direction = { 0, 0 };
	timeSinceLastMove = 1.0f / TILES_PER_SECOND;

	fruit = GetRandomEmptyTile();
	
	aiController.CreatePath(this);
}

bool Snake::MovePlayer()
{
	Vector2 currentIndex = GetIndexFromTile(body[0]);
	Vector2 newIndex = { currentIndex.x + direction.x, currentIndex.y + direction.y };

	Piece* newHead = GetTileFromIndex(newIndex);

	if (newHead == nullptr)
		return false;
	if (std::find(body.begin(), body.end(), newHead) != body.end())
		return false;

	Piece* oldBody = body[body.size() - 1];

	body.erase(body.begin() + body.size() - 1);
	body.insert(body.begin(), newHead);

	aiController.CreatePath(this);

	if (newHead != fruit)
		return true;

	fruit = GetRandomEmptyTile();
	body.push_back(oldBody);

	return true;
}

bool Snake::ValidInputPlayer(Vector2 newDirection)
{
	if (body.size() <= 1)
		return true;

	Vector2 oldDirection = GetIndexFromTile(body[0]) - GetIndexFromTile(body[1]);
	Vector2 factor = (newDirection - oldDirection);
	
	return abs(factor.x) != 2 && abs(factor.y) != 2;
}

void SnakeAI::CreatePath(Snake* game)
{
	DeletePath();

	if (game->body.size() <= 0)
		return;

	Piece* currentPiece = game->body[0];
	tilesInPath.push_back(currentPiece);
	Vector2 targetIndex = game->GetIndexFromTile(game->fruit);

	while (currentPiece != game->fruit && tilesInPath.size() < 100)
	{
		Vector2 currIndex = game->GetIndexFromTile(currentPiece);
		Piece* nextPiece = nullptr;

		for (int i = 0; i < 4; i++)
		{
			Vector2 destiny = currIndex + Vector2{ (float)(i % 2 * (i >= 2 ? 1 : -1)), (float)((i + 1) % 2 * (i >= 2 ? 1 : -1)) };
			Piece* temp = game->GetTileFromIndex(destiny);

			if (temp == nullptr || std::find(game->body.begin(), game->body.end(), temp) != game->body.end())
				continue;

			if (nextPiece == nullptr || Vector2Distance(destiny, targetIndex) < Vector2Distance(game->GetIndexFromTile(nextPiece), targetIndex))
				nextPiece = temp;
		}

		if (nextPiece == nullptr)
		{
			std::cout << "PATHFINDING FAILED. ENCLOSED PATH?\n";
			break;
		}

		currentPiece = nextPiece;
		tilesInPath.push_back(currentPiece);
	}
}

void SnakeAI::DeletePath()
{
	tilesInPath.clear();
}