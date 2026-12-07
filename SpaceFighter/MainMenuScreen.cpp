
#include "MainMenuScreen.h"
#include "GameplayScreen.h"

class LevelSelectScreen : public MenuScreen
{
public:
	LevelSelectScreen()
	{
		SetOnRemove([this](){ AddScreen(new MainMenuScreen()); });
		SetTransitionInTime(0.5f);
		SetTransitionOutTime(0.5f);
		Show();
	}

	virtual void LoadContent(ResourceManager& resourceManager)
	{
		m_pTexture = resourceManager.Load<Texture>("Textures\\Logo.png");
		m_texturePosition = Game::GetScreenCenter() - Vector2::UNIT_Y * 150;

		const int COUNT = 3;
		MenuItem* pItem;
		Font::SetLoadSize(20, true);
		Font* pFont = resourceManager.Load<Font>("Fonts\\Ethnocentric.ttf");

		SetDisplayCount(COUNT);

		enum Items { LEVEL_1, LEVEL_2, BACK };
		std::string text[COUNT] = { "Level 1", "Level 2", "Back" };

		for (int i = 0; i < COUNT; i++)
		{
			pItem = new MenuItem(text[i]);
			pItem->SetPosition(Vector2(100, 100 + 50 * i));
			pItem->SetFont(pFont);
			pItem->SetColor(Color::BLUE);
			pItem->SetSelected(i == 0);
			AddMenuItem(pItem);
		}

		GetMenuItem(LEVEL_1)->SetOnSelect([this](){
			SetOnRemove([this](){ AddScreen(new GameplayScreen(0)); });
			Exit();
		});

		GetMenuItem(LEVEL_2)->SetOnSelect([this](){
			SetOnRemove([this](){ AddScreen(new GameplayScreen(1)); });
			Exit();
		});

		GetMenuItem(BACK)->SetOnSelect(std::bind(&LevelSelectScreen::Exit, this));
	}

	virtual void Update(const GameTime& gameTime)
	{
		bool isSelected = false;
		float alpha = GetAlpha();
		float offset = sinf(gameTime.GetTotalTime() * 10) * 5 + 5;

		for (MenuItem* pItem : GetMenuItems())
		{
			pItem->SetAlpha(alpha);
			isSelected = pItem->IsSelected();
			pItem->SetColor(isSelected ? Color::ORANGERED : Color::DARKGOLDENROD);
			pItem->SetTextOffset(isSelected ? Vector2::UNIT_X * offset : Vector2::ZERO);
		}

		MenuScreen::Update(gameTime);
	}

	virtual void Draw(SpriteBatch& spriteBatch)
	{
		spriteBatch.Begin();
		spriteBatch.Draw(m_pTexture, m_texturePosition, Color::WHITE * GetAlpha(), m_pTexture->GetCenter());
		MenuScreen::Draw(spriteBatch);
		spriteBatch.End();
	}

private:
	Texture* m_pTexture = nullptr;
	Vector2 m_texturePosition;
};

MainMenuScreen::MainMenuScreen()
{
	// when the screen is removed, quit the game
	SetOnRemove([this](){ GetGame()->Quit(); });

	SetTransitionInTime(1);
	SetTransitionOutTime(0.5f);

	Show();
}

void MainMenuScreen::LoadContent(ResourceManager& resourceManager)
{
	// Logo
	m_pTexture = resourceManager.Load<Texture>("Textures\\Logo.png");
	m_texturePosition = Game::GetScreenCenter() - Vector2::UNIT_Y * 150;

	// Create the menu items
	const int COUNT = 2;
	MenuItem *pItem;
	Font::SetLoadSize(20, true);
	Font *pFont = resourceManager.Load<Font>("Fonts\\Ethnocentric.ttf");

	SetDisplayCount(COUNT);

	enum Items { START_GAME, QUIT };
	std::string text[COUNT] = { "Start Game", "Quit" };

	for (int i = 0; i < COUNT; i++)
	{
		pItem = new MenuItem(text[i]);
		pItem->SetPosition(Vector2(100, 100 + 50 * i));
		pItem->SetFont(pFont);
		pItem->SetColor(Color::BLUE);
		pItem->SetSelected(i == 0);
		AddMenuItem(pItem);
	}

	GetMenuItem(START_GAME)->SetOnSelect([this](){
		SetOnRemove([this](){ AddScreen(new LevelSelectScreen()); });
		Exit();
	});

	// bind the Exit method to the quit menu item
	GetMenuItem(QUIT)->SetOnSelect(std::bind(&MainMenuScreen::Exit, this));
}

void MainMenuScreen::Update(const GameTime& gameTime)
{
	bool isSelected = false;
	float alpha = GetAlpha();
	float offset = sinf(gameTime.GetTotalTime() * 10) * 5 + 5;

	for (MenuItem* pItem : GetMenuItems())
	{
		pItem->SetAlpha(alpha);
		isSelected = pItem->IsSelected();
		pItem->SetColor(isSelected ? Color::ORANGERED : Color::DARKGOLDENROD);
		pItem->SetTextOffset(isSelected ? Vector2::UNIT_X * offset : Vector2::ZERO);
	}

	MenuScreen::Update(gameTime);
}

void MainMenuScreen::Draw(SpriteBatch& spriteBatch)
{
	spriteBatch.Begin();
	spriteBatch.Draw(m_pTexture, m_texturePosition, Color::WHITE * GetAlpha(), m_pTexture->GetCenter());
	MenuScreen::Draw(spriteBatch);
	spriteBatch.End();
}
