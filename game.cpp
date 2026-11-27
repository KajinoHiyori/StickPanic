//==========================================
// 
// ゲーム処理[game.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "game.h"
#include "manager.h"
#include "input.h"
#include "meshfield.h"
#include "meshwall.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "playermanager.h"
#include "player_protocol.h"
#include "triangle.h"
#include "LR_length.h"
#include "enemy_running.h"
#include "enemy_bomb.h"
#include "enemy_patrol.h"
#include "item.h"
#include "obsculate.h"
#include "particle.h"
#include "sound.h"
#include "timer.h"
#include "score.h"
#include "gameUI.h"
#include "polygon2D.h"
#include "number2D.h"
#include "meshcylinder.h"
#include "attackchanger.h"
#include "countdown.h"
#include "gamesetUI.h"
#include "texture.h"

//=============================
// 静的メンバ変数宣言
//=============================
CMeshField* CGame::m_pMeshField = NULL;			// メッシュフィールドへのポインタ
CMeshWall* CGame::m_pMeshWall = NULL;			// メッシュウォールへのポインタ
CLeftPlayer* CGame::m_pLeftPlayer = NULL;		// Lplayerへのポインタ
CRightPlayer* CGame::m_pRightPlayer = NULL;		// Rplayerへのポインタ
CBasePlayer* CGame::m_pBasePlayer = NULL;		// Bplayerへのポインタ
CPlayerManager* CGame::m_pPlayerManager = NULL;	// プレイヤー情報へのポインタ
CTriangle* CGame::m_pTriangle = NULL;			// トライアングルへのポインタ
CLRLength* CGame::m_pLRLength = NULL;			// LR間の距離へのポインタ
CTimer* CGame::m_pTimer = NULL;					// タイマーへのポインタ
CScore* CGame::m_pScore = NULL;					// スコアへのポインタ
CPause* CGame::m_pPause = NULL;					// ポーズへのポインタ
CGameUI* CGame::m_pGameUI = NULL;				// ゲームUIへのポインタ
CCountDown* CGame::m_pCountDown = NULL;			// カウントダウンへのポインタ
CGameSetUI* CGame::m_pGameSetUI = NULL;			// ゲームセットへのポインタ

//=============================
// マクロ定義
//=============================
#define BPLAYER_POS			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// Bplayer開始位置
#define LPLAYER_POS			(D3DXVECTOR3(-370.0f, 0.0f, 750.0f))	// Lplayer開始位置
#define RPLAYER_POS			(D3DXVECTOR3(-LPLAYER_POS.x, 0.0f, LPLAYER_POS.z))	// Rplayer開始位置
#define MESHWALL_POS		(D3DXVECTOR3(0.0f, 1200.0f, 0.0f))	// メッシュウォール位置
#define UI_HEIGHT			(20.0f)	// UIの高度設定
#define TRIANGLEAREA_POS	(D3DXVECTOR3(540.0f, 630.0f, 0.0f))	// LR間の距離生成位置
#define TIMER_POS			(D3DXVECTOR3(SCREEN_CENTER.x - NUMBER_WIDTH * 1.5f, UI_HEIGHT, 0.0f))	// タイマー生成位置
#define SCORE_POS			(D3DXVECTOR3(870.0f, UI_HEIGHT, 0.0f))	// スコア生成位置
#define GAME_TIME			(120)	// ゲーム時間
#define ENEMY_GENERATOR		(120)	// 敵生成間隔
#define ITEM_GENGRATOR		(60)	// アイテム生成間隔
#define ATTACKCHANGER_RAD1	(200.0f)	// 攻撃方法変更エリアの半径[最小]
#define ATTACKCHANGER_POS1	(3300.0f)	// 攻撃方法変更エリアの位置[最小]
#define ATTACKCHANGER_RAD2	(350.0f)	// 攻撃方法変更エリアの半径[最大]
#define ATTACKCHANGER_POS2	(3100.0f)	// 攻撃方法変更エリアの位置[最大]
#define VIBRATION		(3000)	// 振動強度
#define DECIDE_VIBTIME	(10)	// 選択時の振動時間

//=============================
// コンストラクタ
//=============================
CGame::CGame(MODE mode) : CScene(mode)
{
	// 値のクリア
	m_state = STATE_NONE;
	CEnemy::ResetCounter();	// 生成間隔のクリア
	CItem::ResetCounter();	// 生成間隔のクリア
}

//=============================
// デストラクタ
//=============================
CGame::~CGame()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CGame::Init(void)
{
	// ステート初期化
	m_state = STATE_START;

	// メッシュフィールド生成
	if (m_pMeshField == NULL)
	{ // 使用されていない場合
		m_pMeshField = CMeshField::Create(INIT_D3DVEC3, CMeshField::TYPE_UNEVEN);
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
	}
	if (m_pRightPlayer == NULL)
	{ // 使用されていない場合
		m_pRightPlayer = CRightPlayer::Create(RPLAYER_POS, INIT_D3DVEC3);
	}
	if (m_pPlayerManager == NULL)
	{ // 使用されていない場合
#ifdef ENABLE_PLAYERMANAGER
		m_pPlayerManager = CPlayerManager::Create();
#endif
	}
	if (m_pTriangle == NULL)
	{ // 使用されていない場合
		D3DXVECTOR3 posLeft = m_pLeftPlayer->GetPosition();
		D3DXVECTOR3 posRight = m_pRightPlayer->GetPosition();
		D3DXVECTOR3 posBase = m_pBasePlayer->GetPosition();
		m_pTriangle = CTriangle::Create(posLeft, posRight, posBase);
	}
	if (m_pLRLength == NULL)
	{ // 使用されていない場合
		m_pLRLength = CLRLength::Create(TRIANGLEAREA_POS, m_pTriangle->GetArea());
	}
	if (m_pTimer == NULL)
	{ // 使用されていない場合
		m_pTimer = CTimer::Create(TIMER_POS, GAME_TIME);
		m_pTimer->SetOperate(false);
	}
	if (m_pScore == NULL)
	{ // 使用されていない場合
		m_pScore = CScore::Create(SCORE_POS, 0);
	}
	if (m_pPause == NULL)
	{ // 使用されていない場合
		m_pPause = CPause::Create();
	}
	if (m_pGameUI == NULL)
	{ // 使用されていない場合
		m_pGameUI = CGameUI::Create();
	}
	if (m_pCountDown == NULL)
	{ // 使用されていない場合
		m_pCountDown = CCountDown::Create();
	}
	if (m_pGameSetUI == NULL)
	{ // 使用されていない場合
		m_pGameSetUI = CGameSetUI::Create();
	}

#ifdef SETSTAGE
	// 障害物の読み込み
	CObsculate::Load();
#endif // SETSTAGE

	// 敵生成間隔を設定
	CEnemy::SetInterval(ENEMY_GENERATOR);
	// アイテム生成間隔を設定
	CItem::SetInterval(ITEM_GENGRATOR);

#ifndef ENEBLE_SWITCHING
	// 攻撃方法変更エリアの接地
	CAttackChanger::Create(D3DXVECTOR3(0.0f, 0.0f, 100.0f), INIT_D3DVEC3, (CAttackChanger::TYPE)(rand() % (int)CAttackChanger::TYPE_MAX), ATTACKCHANGER_RAD1, 100.0f);
	CAttackChanger::Create(D3DXVECTOR3(-ATTACKCHANGER_POS1, 0.0f, ATTACKCHANGER_POS1), INIT_D3DVEC3, CAttackChanger::TYPE_VIOLET, ATTACKCHANGER_RAD1, 100.0f);
	CAttackChanger::Create(D3DXVECTOR3(ATTACKCHANGER_POS1, 0.0f, -ATTACKCHANGER_POS1), INIT_D3DVEC3, CAttackChanger::TYPE_GREEN, ATTACKCHANGER_RAD1, 100.0f);
	CAttackChanger::Create(D3DXVECTOR3(-ATTACKCHANGER_POS2, 0.0f, -ATTACKCHANGER_POS2), INIT_D3DVEC3, CAttackChanger::TYPE_VIOLET, ATTACKCHANGER_RAD2, 100.0f);
	CAttackChanger::Create(D3DXVECTOR3(ATTACKCHANGER_POS2, 0.0f, ATTACKCHANGER_POS2), INIT_D3DVEC3, CAttackChanger::TYPE_GREEN, ATTACKCHANGER_RAD2, 100.0f);
#endif // !ENEBLE_SWITCHING
	
	return E_FAIL;
}

//=============================
// 終了処理
//=============================
void CGame::Uninit(void)
{
#ifdef SETSTAGE
	// 障害物の書き出し
	//CObsculate::Save();
#endif
	// 各ポインタのクリア
	m_pTriangle = NULL;			// トライアングルへのポインタ
	m_pMeshField = NULL;		// メッシュフィールドへのポインタ
	m_pMeshWall = NULL;			// メッシュウォールへのポインタ
	m_pLeftPlayer = NULL;		// Lplayerへのポインタ
	m_pRightPlayer = NULL;		// Rplayerへのポインタ
	m_pBasePlayer = NULL;		// Bplayerへのポインタ
	m_pPlayerManager = NULL;	// プレイヤー情報へのポインタ
	m_pTriangle = NULL;			// トライアングルへのポインタ
	m_pLRLength = NULL;			// LR間の距離へのポインタ
	m_pTimer = NULL;			// タイマーへのポインタ
	m_pScore = NULL;			// スコアへのポインタ
	m_pPause = NULL;			// ポーズへのポインタ
	m_pGameUI = NULL;			// ゲームUIへのポインタ
	m_pCountDown = NULL;		// カウントダウンへのポインタ
	m_pGameSetUI = NULL;		// ゲームセットへのポインタ
}

//=============================
// 更新処理
//=============================
void CGame::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pInpuutKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	CFade* pFade = CManager::GetFade();

//#ifdef _DEBUG
//	if (pInpuutKeyboard->GetTrigger(DIK_RETURN) == true)
//	{
//		m_state = STATE_CLEAR;
//		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_RESULT, CFade::STATE_FADEOUT, m_pScore->Get());
//	}
//	if (pInpuutKeyboard->GetTrigger(DIK_SPACE) == true)
//	{
//		m_state = STATE_LOSER;
//		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_RESULT, CFade::STATE_FADEOUT, m_pScore->Get());
//	}
//#endif // _DEBUG

	// ゲーム終了フラグが立っていれば遷移
	if (CManager::GetFadeState() == CFade::STATE_FADENONE && (m_state == STATE_CLEAR || m_state == STATE_LOSER) 
		&& (pInpuutKeyboard->GetTrigger(DIK_RETURN) == true 
			|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_START) == true
			|| CManager::GetInputMouse()->GetTrigger(CInputMouse::BUTTON_LEFT) == true))
	{
		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_RESULT, CFade::STATE_FADEOUT, m_pScore->Get());
		int nLeft = pJoypad->GetVibrationLeft();
		int nRight = pJoypad->GetVibrationRight();
		nLeft += VIBRATION;
		nRight += VIBRATION;
		pJoypad->SetVibration(nLeft, nRight, DECIDE_VIBTIME);
	}

	// 自動生成処理
	Generator();
}

//=============================
// 描画処理
//=============================
void CGame::Draw(void)
{
}

//=============================
// 自動生成処理
//=============================
void CGame::Generator(void)
{
	if (GetEneblePause() == true || GetState() != CGame::STATE_GAMING)
	{ // ポーズ中||ゲーム中出ない場合は早期リターン
		return;
	}

	CEnemy::Generator();	// 敵生成処理
	CItem::Generator();		// アイテム生成処理
}