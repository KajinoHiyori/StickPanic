//==========================================
// 
// APP終了処理[quit.cpp]
// Author : Kajino Hiyori _Create2026/08/24~
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "quit.h"
#include "manager.h"
#include "polygon2D.h"
#include "texture.h"
#include "input.h"
#include "fade.h"
#include "scene.h"
#include "title.h"
#include "game.h"
#include "result.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define BG_POS			(SCREEN_CENTER)	// BGの位置
#define BG_WIDTH		(240.0f)	// BGの横幅
#define BG_HEIGHT		(135.0f)	// BGの縦幅
#define YES_POS			(D3DXVECTOR3(BG_POS.x - 100.0f, BG_POS.y + 75.0f, 0.0f))	// YESの位置
#define NO_POS			(D3DXVECTOR3(BG_POS.x + 100.0f, BG_POS.y + 75.0f, 0.0f))	// NOの位置
#define SELECT_WIDTH	(92.0f)	// 選択ボタンの横幅
#define SELECT_HEIGHT	(35.5f)	// 選択ボタンの縦幅
#define ESC_RATE		(0.75f)	// ESCの拡大率
#define ESC_POS			(D3DXVECTOR3(BG_POS.x + BG_WIDTH - ESC_WIDTH, BG_POS.y - BG_HEIGHT - ESC_HEIGHT, 0.0f))	// ESCの位置
#define ESC_WIDTH		(45.0f * ESC_RATE)		// ESCの横幅
#define ESC_HEIGHT		(ESC_WIDTH)	// ESCの縦幅

//=============================
// 静的メンバ変数宣言
//=============================
const char* CQuit::m_apFilename[CQuit::TYPE_MAX] =
{
	"data\\TEXTURE\\pause\\pause_000.png",
	"data\\TEXTURE\\quit\\quit_000.png",	// 赤バツの背景
	"data\\TEXTURE\\quit\\quit_001.png",		// 赤バツ
	"data\\TEXTURE\\quit\\quit_002.png",		// 背景
	"data\\TEXTURE\\quit\\quit_003.png",		// YES
	"data\\TEXTURE\\quit\\quit_004.png",		// NO
};

//=============================
// コンストラクタ
//=============================
CQuit::CQuit(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_menu = MENU_NO;	// 現在選択されているメニュー
	m_bQuit = false;	// ポーズ状態[true : ポーズ中 / false : ポーズ中でない]
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報[object継承無]
	m_bDisp = true;	// 表示状態
	m_nFrame = 0;
	m_mousePos = INIT_D3DVEC3;
	m_mousePosOld = INIT_D3DVEC3;
}

//=============================
// デストラクタ
//=============================
CQuit::~CQuit()
{

}

//=============================
// ポーズ生成処理
//=============================
CQuit* CQuit::Create(void)
{
	CQuit* pQuit = NULL;
	if (pQuit == NULL)
	{ // クリアに成功
		pQuit = new CQuit;
		if (pQuit != NULL)
		{ // インスタンス生成に成功
			pQuit->Init();
			pQuit->SetType(CObject::TYPE_QUIT);
			return pQuit;
		}
	}
	// 生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CQuit::Init(void)
{
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	// ポリゴンの用意
	m_apPolygon[CQuit::TYPE_ALLBG] = CPolygon2D::Create(SCREEN_CENTER, (float)SCREEN_WIDTH * 0.5f, (float)SCREEN_HEIGHT * 0.5f, COLOR_WHITE);
	m_apPolygon[CQuit::TYPE_ESCBG] = CPolygon2D::Create(ESC_POS, ESC_WIDTH, ESC_HEIGHT, COLOR_WHITE);
	m_apPolygon[CQuit::TYPE_ESCCROSS] = CPolygon2D::Create(ESC_POS, ESC_WIDTH, ESC_HEIGHT, COLOR_BLACK);
	m_apPolygon[CQuit::TYPE_BG] = CPolygon2D::Create(BG_POS, BG_WIDTH, BG_HEIGHT, COLOR_WHITE);
	m_apPolygon[CQuit::TYPE_YES] = CPolygon2D::Create(YES_POS, SELECT_WIDTH, SELECT_HEIGHT, COLOR_WHITE);
	m_apPolygon[CQuit::TYPE_NO] = CPolygon2D::Create(NO_POS, SELECT_WIDTH, SELECT_HEIGHT, COLOR_WHITE);

	// テクスチャ指定
	for (int nCntQuit = 0; nCntQuit < CQuit::TYPE_MAX; nCntQuit++)
	{
		int nIdx = pTexture->Register(m_apFilename[nCntQuit]);
		m_apPolygon[nCntQuit]->SetTextureIdx(nIdx);
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CQuit::Uninit(void)
{
	for (int nCntQuit = 0; nCntQuit < CQuit::TYPE_MAX; nCntQuit++)
	{
		if (m_apPolygon[nCntQuit] != NULL)
		{ // 使用されていた場合
			m_apPolygon[nCntQuit]->Uninit();
			m_apPolygon[nCntQuit] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CQuit::Update(void)
{
	// 入力情報
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();

	if (CManager::GetMode() != CScene::MODE_TITLE || m_bQuit == false)
	{ // タイトル中でない
		return;
	}

	// 通常の選択処理
	NormalSelect();
	
	// マウスでの選択処理
	MouseSelect();

	// 選択ごとの色変更
	SetModeColor();

	// 決定処理
	DecisionMenu();
}

//=============================
// 描画処理
//=============================
void CQuit::Draw(void)
{
	if (m_bQuit == true && m_bDisp == true)
	{ // ポーズ中のみ描画
		for (int nCntQuit = 0; nCntQuit < CQuit::TYPE_MAX; nCntQuit++)
		{
			if (m_apPolygon[nCntQuit] != NULL)
			{ // ポリゴンの描画
				m_apPolygon[nCntQuit]->Draw();
			}
		}
	}
}

//=============================
// マウスでの選択処理
//=============================
void CQuit::MouseSelect(void)
{
	if (m_bQuit == false)
	{ // 初期化
		m_menu = MENU_NO;
	}

	// 入力情報取得
	CInputMouse* pMouse = CManager::GetInputMouse();
	m_mousePosOld = m_mousePos;
	m_mousePos = pMouse->GetClientPos();
	
	if (m_mousePos == m_mousePosOld)
	{ // マウス操作が行われていない場合早期リターン
		return;
	}
	if (m_mousePos.x >= m_apPolygon[TYPE_YES]->GetPosition().x - SELECT_WIDTH
		&& m_mousePos.x <= m_apPolygon[TYPE_YES]->GetPosition().x + SELECT_WIDTH
		&& m_mousePos.y >= m_apPolygon[TYPE_YES]->GetPosition().y - SELECT_HEIGHT
		&& m_mousePos.y <= m_apPolygon[TYPE_YES]->GetPosition().y + SELECT_HEIGHT)
	{ // YESを選択
		if (m_menu != MENU_YES)
		{
			m_menu = MENU_YES;
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
	}
	else if (m_mousePos.x >= m_apPolygon[TYPE_NO]->GetPosition().x - SELECT_WIDTH
		&& m_mousePos.x <= m_apPolygon[TYPE_NO]->GetPosition().x + SELECT_WIDTH
		&& m_mousePos.y >= m_apPolygon[TYPE_NO]->GetPosition().y - SELECT_HEIGHT
		&& m_mousePos.y <= m_apPolygon[TYPE_NO]->GetPosition().y + SELECT_HEIGHT)
	{ // NOを選択
		if (m_menu != MENU_NO)
		{
			m_menu = MENU_NO;
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
	}
	else if (m_mousePos.x >= m_apPolygon[TYPE_ESCBG]->GetPosition().x - ESC_WIDTH
		&& m_mousePos.x <= m_apPolygon[TYPE_ESCBG]->GetPosition().x + ESC_WIDTH
		&& m_mousePos.y >= m_apPolygon[TYPE_ESCBG]->GetPosition().y - ESC_HEIGHT
		&& m_mousePos.y <= m_apPolygon[TYPE_ESCBG]->GetPosition().y + ESC_HEIGHT)
	{ // QUITを選択
		if (m_menu != MENU_QUIT)
		{
			m_menu = MENU_QUIT;
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
	}
}

//=============================
// 通常の選択処理
//=============================
void CQuit::NormalSelect(void)
{
	// 入力情報
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	if (pKeyboard->GetRepeat(DIK_A) == true
		|| pKeyboard->GetTrigger(DIK_LEFTARROW) == true
		|| pJoypad->GetRepeat(CInputJoypad::JOYKEY_LEFT) == true
		|| pJoypad->GetLeftStickRepeat(CInputJoypad::JOYKEY_LSTICK_LEFT) == true	// 左
		|| pKeyboard->GetRepeat(DIK_D) == true
		|| pKeyboard->GetTrigger(DIK_RIGHTARROW) == true
		|| pJoypad->GetRepeat(CInputJoypad::JOYKEY_RIGHT) == true
		|| pJoypad->GetLeftStickRepeat(CInputJoypad::JOYKEY_LSTICK_RIGHT) == true)	// 右
	{ // 左右が押された
		switch (m_menu)
		{
		case MENU_YES:	// YES
			m_menu = MENU_NO;
			break;

		case MENU_NO:	// NO
			m_menu = MENU_YES;
			break;

		case MENU_QUIT:	// QUIT
			m_menu = MENU_NO;
			break;
		}
		CManager::GetSound()->Play(CSound::SE_SELECT);
	}
}

//=============================
// モードごとの色変更処理
//=============================
void CQuit::SetModeColor(void)
{
	switch (m_menu)
	{
	case MENU_YES:	// YES
		m_apPolygon[TYPE_ESCBG]->SetColor(COLOR_WHITE);
		m_apPolygon[TYPE_ESCCROSS]->SetColor(COLOR_BLACK);
		m_apPolygon[TYPE_YES]->SetColor(COLOR_YELLOW);
		m_apPolygon[TYPE_NO]->SetColor(COLOR_WHITE);
		break;

	case MENU_NO:	// NO
		m_apPolygon[TYPE_ESCBG]->SetColor(COLOR_WHITE);
		m_apPolygon[TYPE_ESCCROSS]->SetColor(COLOR_BLACK);
		m_apPolygon[TYPE_YES]->SetColor(COLOR_WHITE);
		m_apPolygon[TYPE_NO]->SetColor(COLOR_YELLOW);
		break;

	case MENU_QUIT:	// QUIT
		m_apPolygon[TYPE_ESCBG]->SetColor(COLOR_RED);
		m_apPolygon[TYPE_ESCCROSS]->SetColor(COLOR_WHITE);
		m_apPolygon[TYPE_YES]->SetColor(COLOR_WHITE);
		m_apPolygon[TYPE_NO]->SetColor(COLOR_WHITE);
		break;
	}
}

//=============================
// 決定処理
//=============================
void CQuit::DecisionMenu(void)
{
	if (m_nFrame == 0 && m_bQuit == true)
	{
		m_nFrame = 1;
		return;
	}

	// 入力情報取得
	CInputMouse* pMouse = CManager::GetInputMouse();
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	// マウスクリックでの判定
	if (pMouse->GetTrigger(CInputMouse::BUTTON_LEFT) == true)
	{
		D3DXVECTOR3 posMouse = pMouse->GetClientPos();
		if (posMouse.x >= m_apPolygon[TYPE_YES]->GetPosition().x - SELECT_WIDTH
			&& posMouse.x <= m_apPolygon[TYPE_YES]->GetPosition().x + SELECT_WIDTH
			&& posMouse.y >= m_apPolygon[TYPE_YES]->GetPosition().y - SELECT_HEIGHT
			&& posMouse.y <= m_apPolygon[TYPE_YES]->GetPosition().y + SELECT_HEIGHT)
		{ // YESを選択
			DestroyApp();
		}
		else if (posMouse.x >= m_apPolygon[TYPE_NO]->GetPosition().x - SELECT_WIDTH
			&& posMouse.x <= m_apPolygon[TYPE_NO]->GetPosition().x + SELECT_WIDTH
			&& posMouse.y >= m_apPolygon[TYPE_NO]->GetPosition().y - SELECT_HEIGHT
			&& posMouse.y <= m_apPolygon[TYPE_NO]->GetPosition().y + SELECT_HEIGHT)
		{ // NOを選択
			m_nFrame = 0;
			m_bQuit = false;
			CManager::GetSound()->Play(CSound::SE_ENTER);
		}
		else if (posMouse.x >= m_apPolygon[TYPE_ESCBG]->GetPosition().x - ESC_WIDTH
			&& posMouse.x <= m_apPolygon[TYPE_ESCBG]->GetPosition().x + ESC_WIDTH
			&& posMouse.y >= m_apPolygon[TYPE_ESCBG]->GetPosition().y - ESC_HEIGHT
			&& posMouse.y <= m_apPolygon[TYPE_ESCBG]->GetPosition().y + ESC_HEIGHT)
		{ // QUITを選択
			m_nFrame = 0;
			m_bQuit = false;
			CManager::GetSound()->Play(CSound::SE_ENTER);
		}
	}

	// キーボード[Y/N]での判定
	if (pKeyboard->GetTrigger(DIK_Y) == true)
	{ // 終了
		DestroyApp();
	}
	else if (pKeyboard->GetTrigger(DIK_N) == true)
	{ // 続行
		m_nFrame = 0;
		m_bQuit = false;
		CManager::GetSound()->Play(CSound::SE_ENTER);
	}

	// それ以外での判定
	if (pKeyboard->GetTrigger(DIK_RETURN) == true
		|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
	{
		if (m_menu == MENU_YES)
		{
			DestroyApp();
		}
		else
		{
			m_nFrame = 0;
			m_bQuit = false;
			CManager::GetSound()->Play(CSound::SE_ENTER);
		}
	}
}