//==========================================
// 
// タイトル処理[title.cpp]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "title.h"
#include "titleUI.h"
#include "quit.h"
#include "manager.h"
#include "input.h"
#include "renderer.h"
#include "sound.h"
#include "meshfield.h"
#include "meshwall.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "enemy.h"

//=============================
// マクロ定義
//=============================
#define BPLAYER_POS		(D3DXVECTOR3(0.0f, 100.0f, 100.0f))			// Bplayer開始位置
#define LPLAYER_POS		(D3DXVECTOR3(-100.0f, 0.0f, 0.0f))	// Lplayer開始位置
#define RPLAYER_POS		(D3DXVECTOR3(100.0f, 0.0f, 0.0f))		// Rplayer開始位置
#define MESHWALL_POS	(D3DXVECTOR3(0.0f, 1200.0f, 0.0f))		// メッシュウォール位置

//=============================
// 静的メンバ変数宣言
//=============================
CMeshField* CTitle::m_pMeshField = NULL;	// メッシュフィールドへのポインタ
CMeshWall* CTitle::m_pMeshWall = NULL;		// メッシュウォールへのポインタ
CLeftPlayer* CTitle::m_pLeftPlayer = NULL;	// Lplayerへのポインタ
CRightPlayer* CTitle::m_pRightPlayer = NULL;	// Rplayerへのポインタ
CBasePlayer* CTitle::m_pBasePlayer = NULL;		// Bplayerへのポインタ
CTitleUI* CTitle::m_pTitleUI = NULL;		// タイトルUIへのポインタ
CQuit* CTitle::m_pQuit = NULL;				// APP終了へのポインタ

//=============================
// コンストラクタ
//=============================
CTitle::CTitle(MODE mode) : CScene(mode)
{
	
}

//=============================
// デストラクタ
//=============================
CTitle::~CTitle()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CTitle::Init(void)
{
	// BGMの再生
	CSound* pSound = CManager::GetSound();
	pSound->Play(CSound::BGM_TITLE);

	// メッシュフィールド生成
	if (m_pMeshField == NULL)
	{ // 使用されていない場合
		m_pMeshField = CMeshField::Create(INIT_D3DVEC3, CMeshField::TYPE_FLAT);
	}
	// メッシュウォール生成
	if (m_pMeshWall == NULL)
	{ // 使用されていない場合
		m_pMeshWall = CMeshWall::Create(INIT_D3DVEC3, D3DXVECTOR3(0.0f, HALF_D3DXPI * 0.5f, 0.0f));
	}
	// プレイヤー生成
	if (m_pBasePlayer == NULL)
	{ // 使用されていない場合
		m_pBasePlayer = CBasePlayer::Create(BPLAYER_POS, D3DXVECTOR3(0.0f, D3DX_PI, 0.0f));
	}
	if (m_pLeftPlayer == NULL)
	{ // 使用されていない場合
		m_pLeftPlayer = CLeftPlayer::Create(LPLAYER_POS, INIT_D3DVEC3);
		m_pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_GAME, false, 0);
	}
	if (m_pRightPlayer == NULL)
	{ // 使用されていない場合
		m_pRightPlayer = CRightPlayer::Create(RPLAYER_POS, INIT_D3DVEC3);
		m_pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_GAME, false, 0);
	}
	if (m_pTitleUI == NULL)
	{ // 使用されていない場合
		m_pTitleUI = CTitleUI::Create();
	}
	if (m_pQuit == NULL)
	{ // 使用されていない場合
		m_pQuit = CQuit::Create();
	}

	// タイトル用の敵設置
	CEnemy::SetTitle();
	return E_FAIL;
}

//=============================
// 終了処理
//=============================
void CTitle::Uninit(void)
{
	m_pMeshField = NULL;		// メッシュフィールドへのポインタ
	m_pMeshWall = NULL;			// メッシュウォールへのポインタ
	m_pLeftPlayer = NULL;		// Lplayerへのポインタ
	m_pRightPlayer = NULL;		// Rplayerへのポインタ
	m_pBasePlayer = NULL;		// Bplayerへのポインタ
	m_pTitleUI = NULL;		// タイトルUIへのポインタ
	m_pQuit = NULL;			// APP終了へのポインタ
}

//=============================
// 更新処理
//=============================
void CTitle::Update(void)
{
	
}

//=============================
// 描画処理
//=============================
void CTitle::Draw(void)
{

}