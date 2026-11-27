//========================================================
// 
// タイトルUI処理[gamesetUI.cpp]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "gamesetUI.h"
#include "polygon2D.h"
#include "texture.h"
#include "manager.h"
#include "scene.h"
#include "game.h"
#include "result.h"
#include "debugproc.h"
#include "input.h"
#include "quit.h"
#include "leftplayer.h"
#include "rightplayer.h"

//=============================
// マクロ定義
//=============================
#define GAMESET_POS			(SCREEN_CENTER)	// ゲームセット位置
#define GAMESET_RATE		(0.5f)		// ゲームセット拡大率
#define GAMESET_WIDTH		(768.0f * GAMESET_RATE)	// ゲームセット幅
#define GAMESET_HEIGHT		(384.0f * GAMESET_RATE)	// ゲームセット高さ

//=============================
// 静的メンバ変数宣言
//=============================
const char* CGameSetUI::m_apFileName[CGameSetUI::TYPE_MAX] =
{
	"data\\TEXTURE\\gameUI\\gameset.png",	// ロゴ
};

//=============================
// コンストラクタ
//=============================
CGameSetUI::CGameSetUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 中身のクリア
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
	m_bDisp = false;
}

//=============================
// デストラクタ
//=============================
CGameSetUI::~CGameSetUI()
{

}

//=============================
// 生成処理
//=============================
CGameSetUI* CGameSetUI::Create(void)
{
	CGameSetUI* pGameSetUI = NULL;
	if (pGameSetUI == NULL)
	{ // NULLが設定できている場合
		pGameSetUI = new CGameSetUI;
		if (pGameSetUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pGameSetUI->Init();

			// 種類設定
			pGameSetUI->SetType(TYPE_TITLEUI);

			return pGameSetUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CGameSetUI::Init(void)
{
	// ポリゴンの用意
	m_apPolygon[TYPE_GAMESET] = CPolygon2D::Create(GAMESET_POS, GAMESET_WIDTH, GAMESET_HEIGHT, COLOR_WHITE);
		
	// テクスチャ指定
	CTexture* pTexture = CManager::GetTexture();
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{
			int nIdx = pTexture->Register(m_apFileName[nCntType]);
			m_apPolygon[nCntType]->SetTextureIdx(nIdx);
		}
	}
	
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGameSetUI::Uninit(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{ // ポリゴンの終了処理
			m_apPolygon[nCntType]->Uninit();
			delete m_apPolygon[nCntType];
			m_apPolygon[nCntType] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CGameSetUI::Update(void)
{
	// シーンごとに処理を変更
	switch (CManager::GetMode())
	{
	case CScene::MODE_GAME:	// タイトル
		// タイトル処理
		UpdateGame();
		break;

	default:
		break;
	}
}

//=============================
// 描画処理
//=============================
void CGameSetUI::Draw(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL && m_bDisp == true)
		{ // ポリゴンの描画処理
			m_apPolygon[nCntType]->Draw();
		}
	}
}

//=============================
// タイトルでの更新処理
//=============================
void CGameSetUI::UpdateGame(void)
{
	CGame::STATE state = static_cast<CGame*>(CManager::GetScene())->GetState();
	if (state == CGame::STATE_CLEAR || state == CGame::STATE_LOSER)
	{
		m_bDisp = true;
	}
	else
	{
		m_bDisp = false;
	}
}