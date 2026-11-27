//==========================================
// 
// タイトル処理[credit.cpp]
// Author : Kajino Hiyori _Create2026/08/21
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "credit.h"
#include "creditUI.h"
#include "manager.h"
#include "input.h"
#include "renderer.h"
#include "sound.h"
#include "meshfield.h"
#include "meshwall.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"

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
CMeshField* CCredit::m_pMeshField = NULL;	// メッシュフィールドへのポインタ
CMeshWall* CCredit::m_pMeshWall = NULL;		// メッシュウォールへのポインタ
CLeftPlayer* CCredit::m_pLeftPlayer = NULL;	// Lplayerへのポインタ
CRightPlayer* CCredit::m_pRightPlayer = NULL;	// Rplayerへのポインタ
CBasePlayer* CCredit::m_pBasePlayer = NULL;		// Bplayerへのポインタ
CCreditUI* CCredit::m_pCreditUI = NULL;		// タイトルUIへのポインタ

//=============================
// コンストラクタ
//=============================
CCredit::CCredit(MODE mode) : CScene(mode)
{
	
}

//=============================
// デストラクタ
//=============================
CCredit::~CCredit()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CCredit::Init(void)
{
	// BGMの再生
	CSound* pSound = CManager::GetSound();
	pSound->Play(CSound::BGM_CREDIT);

	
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
		m_pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_RANKING, false, 0);
	}
	if (m_pRightPlayer == NULL)
	{ // 使用されていない場合
		m_pRightPlayer = CRightPlayer::Create(RPLAYER_POS, INIT_D3DVEC3);
		m_pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_RANKING, false, 0);
	}
	if (m_pCreditUI == NULL)
	{ // 使用されていない場合
		m_pCreditUI = CCreditUI::Create();
	}
	return E_FAIL;
}

//=============================
// 終了処理
//=============================
void CCredit::Uninit(void)
{
	m_pMeshField = NULL;		// メッシュフィールドへのポインタ
	m_pMeshWall = NULL;			// メッシュウォールへのポインタ
	m_pLeftPlayer = NULL;		// Lplayerへのポインタ
	m_pRightPlayer = NULL;		// Rplayerへのポインタ
	m_pBasePlayer = NULL;		// Bplayerへのポインタ
	m_pCreditUI = NULL;		// タイトルUIへのポインタ
}

//=============================
// 更新処理
//=============================
void CCredit::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pInpuutKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	CInputMouse* pMouse = CManager::GetInputMouse();

	// フェード情報
	CFade* pFade = CManager::GetFade();

	if (CManager::GetFadeState() == CFade::STATE_FADENONE)
	{
		// 遷移
		if ((pInpuutKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_START) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
			|| pMouse->GetTrigger(CInputMouse::BUTTON_LEFT) == true)
		{
			pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_TITLE);
			CManager::GetSound()->Play(CSound::SE_ENTER);
		}
	}
}

//=============================
// 描画処理
//=============================
void CCredit::Draw(void)
{
}