
#include "MainMenuScreen.h"
#include "GameplayScreen.h"

class ControlsScreen : public MenuScreen
{
public:
	ControlsScreen()
	{
		SetOnRemove([this](){ AddScreen(new MainMenuScreen()); });
		SetTransitionInTime(0.5f);
		SetTransitionOutTime(0.5f);
		Show();
	}

	virtual void LoadContent(ResourceManager& resourceManager)
	{
		Font::SetLoadSize(24, true);
		m_pFont = resourceManager.Load<Font>("Fonts\\Arialbd.ttf");

		MenuItem* pBack = new MenuItem("Back");
		pBack->SetPosition(Vector2(100, 500));
		pBack->SetFont(m_pFont);
		pBack->SetColor(Color::BLUE);
		pBack->SetSelected(true);
		AddMenuItem(pBack);
		SetDisplayCount(1);
		pBack->SetOnSelect(std::bind(&ControlsScreen::Exit, this));
	}

	virtual void Draw(SpriteBatch& spriteBatch)
	{
		spriteBatch.Begin();

		std::string title = "CONTROLS";
		std::string movement = "Arrow Keys - Move";
		std::string fire = "Space - Fire";
		const Vector2 center = Game::GetScreenCenter();

		spriteBatch.DrawString(m_pFont, &title, center - Vector2::UNIT_Y * 150, Color::WHITE,
			TextAlign::Center);
		spriteBatch.DrawString(m_pFont, &movement, center - Vector2::UNIT_Y * 100, Color::WHITE,
			TextAlign::Center);
		spriteBatch.DrawString(m_pFont, &fire, center - Vector2::UNIT_Y * 50, Color::WHITE,
			TextAlign::Center);
		MenuScreen::Draw(spriteBatch);

		spriteBatch.End();
	}

private:
	Font* m_pFont = nullptr;
};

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
	const int COUNT = 3;
	MenuItem *pItem;
	Font::SetLoadSize(20, true);
	Font *pFont = resourceManager.Load<Font>("Fonts\\Ethnocentric.ttf");

	SetDisplayCount(COUNT);

	enum Items { START_GAME, CONTROLS, QUIT };
	std::string text[COUNT] = { "Start Game", "Controls", "Quit" };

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

	GetMenuItem(CONTROLS)->SetOnSelect([this](){
		SetOnRemove([this](){ AddScreen(new ControlsScreen()); });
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
