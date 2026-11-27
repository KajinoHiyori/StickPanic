//==========================================
// 
// タイトル処理[ranking.cpp]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "ranking.h"
#include "manager.h"
#include "input.h"
#include "renderer.h"
#include "sound.h"
#include "meshfield.h"
#include "meshwall.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "ranking_data.h"
#include "rankingUI.h"
#include "decoration.h"

//=============================
// マクロ定義
//=============================
#define RANLING_POS		(D3DXVECTOR3(565.0f, 150.0f, 0.0f))	// ランキングデータの表示位置
#define BPLAYER_POS		(D3DXVECTOR3(0.0f, 100.0f, 100.0f))			// Bplayer開始位置
#define LPLAYER_POS		(D3DXVECTOR3(-350.0f, 0.0f, 0.0f))	// Lplayer開始位置
#define RPLAYER_POS		(D3DXVECTOR3(350.0f, 0.0f, 0.0f))		// Rplayer開始位置
#define MESHWALL_POS	(D3DXVECTOR3(0.0f, 1200.0f, 0.0f))		// メッシュウォール位置
#define NEXT_MODE		(240)	//	次のモードに遷移するまでの間隔
#define VIBRATION		(3000)	// 振動強度
#define DECIDE_VIBTIME	(10)	// 選択時の振動時間

//=============================
// 静的メンバ変数宣言
//=============================
CMeshField* CRanking::m_pMeshField = NULL;	// メッシュフィールドへのポインタ
CMeshWall* CRanking::m_pMeshWall = NULL;		// メッシュウォールへのポインタ
CLeftPlayer* CRanking::m_pLeftPlayer = NULL;	// Lplayerへのポインタ
CRightPlayer* CRanking::m_pRightPlayer = NULL;	// Rplayerへのポインタ
CBasePlayer* CRanking::m_pBasePlayer = NULL;		// Bplayerへのポインタ

//=============================
// コンストラクタ
//=============================
CRanking::CRanking(MODE mode, int nScore) : CScene(mode)
{
	// 値のクリア
	m_pRankingData = NULL;
	m_nRanking = nScore;
	m_nCounter = 0;
}

//=============================
// デストラクタ
//=============================
CRanking::~CRanking()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CRanking::Init(void)
{
	// BGMの再生
	CSound* pSound = CManager::GetSound();
	pSound->Play(CSound::BGM_RANKING);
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
		//m_pBasePlayer = CBasePlayer::Create(BPLAYER_POS, D3DXVECTOR3(0.0f, D3DX_PI, 0.0f));
	}
	if (m_pLeftPlayer == NULL)
	{ // 使用されていない場合
		m_pLeftPlayer = CLeftPlayer::Create(LPLAYER_POS, D3DXVECTOR3(0.0f, -0.5f, 0.0f));
		m_pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_APPLAUSE, false, 0);
	}
	if (m_pRightPlayer == NULL)
	{ // 使用されていない場合
		m_pRightPlayer = CRightPlayer::Create(RPLAYER_POS, D3DXVECTOR3(0.0f, 0.5f, 0.0f));
		m_pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_APPLAUSE, false, 0);
	}
	if (m_pRankingData == NULL)
	{ // 使用されていない場合
		m_pRankingData = CRankingData::Create(m_nRanking, RANLING_POS);
	}

	// ランキングUIの生成
	CRankingUI::Create();

	// 飾りの用意
	CDecoration::RandomGenerator();

	return E_FAIL;
}

//=============================
// 終了処理
//=============================
void CRanking::Uninit(void)
{
	// 値のクリア
	m_pMeshField = NULL;		// メッシュフィールドへのポインタ
	m_pMeshWall = NULL;			// メッシュウォールへのポインタ
	m_pLeftPlayer = NULL;		// Lplayerへのポインタ
	m_pRightPlayer = NULL;		// Rplayerへのポインタ
	m_pBasePlayer = NULL;		// Bplayerへのポインタ
	m_pRankingData = NULL;
}

//=============================
// 更新処理
//=============================
void CRanking::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pInpuutKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	// フェード情報
	CFade* pFade = CManager::GetFade();

	// カウンター加算
	m_nCounter++;

	// 遷移
	if ((pInpuutKeyboard->GetTrigger(DIK_RETURN) == true 
		|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_START) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true
		|| CManager::GetInputMouse()->GetTrigger(CInputMouse::BUTTON_LEFT) == true
		|| m_nCounter >= NEXT_MODE) 
		&& CManager::GetFadeState() == CFade::STATE_FADENONE)
	{
		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_TITLE);
		CManager::GetSound()->Play(CSound::SE_ENTER);
		int nLeft = pJoypad->GetVibrationLeft();
		int nRight = pJoypad->GetVibrationRight();
		nLeft += VIBRATION;
		nRight += VIBRATION;
		pJoypad->SetVibration(nLeft, nRight, DECIDE_VIBTIME);
	}
}

//=============================
// 描画処理
//=============================
void CRanking::Draw(void)
{
}