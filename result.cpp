//==========================================
// 
// リザルト処理[result.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object3D.h"
#include "result.h"
#include "manager.h"
#include "input.h"
#include "renderer.h"
#include "sound.h"
#include "meshfield.h"
#include "meshwall.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "debugproc.h"
#include "texture.h"
#include "enemy.h"
#include "light.h"
#include "decoration.h"

//=============================
// マクロ定義
//=============================
#define RANLING_POS		(D3DXVECTOR3(440.0f, 100.0f, 0.0f))	// ランキングデータの表示位置
#define BPLAYER_POS		(D3DXVECTOR3(0.0f, 100.0f, 0.0f))			// Bplayer開始位置
#define BPLAYEROVER_POS	(D3DXVECTOR3(0.0f, 45.0f, 40.0f))		// Bplayer開始位置
#define BPLAYER_ROT		(D3DXVECTOR3(2.74f, -2.88f, 0.21f))			// Bplayer開始位置
#define LPLAYER_POS		(D3DXVECTOR3(-DISTANCE, 0.0f, 0.0f))	// Lplayer開始位置
#define RPLAYER_POS		(D3DXVECTOR3(DISTANCE, 0.0f, 0.0f))		// Rplayer開始位置
#define MESHWALL_POS	(D3DXVECTOR3(0.0f, 1200.0f, 0.0f))		// メッシュウォール位置
#define SPEED			(0.02f)	// 回転速度
#define DISTANCE		(200.0f)	// 距離
#define MOVE			(4.0f)	// 移動速度
#define OVER_POSX		(120.0f)	// ゲームオーバー時の位置処理
#define NEXT_MODE		(240)	//	次のモードに遷移するまでの間隔
#define VIBRATION		(3000)	// 振動強度
#define DECIDE_VIBTIME	(10)	// 選択時の振動時間

//=============================
// 静的メンバ変数宣言
//=============================
CMeshField* CResult::m_pMeshField = NULL;	// メッシュフィールドへのポインタ
CMeshWall* CResult::m_pMeshWall = NULL;		// メッシュウォールへのポインタ
CLeftPlayer* CResult::m_pLeftPlayer = NULL;	// Lplayerへのポインタ
CRightPlayer* CResult::m_pRightPlayer = NULL;	// Rplayerへのポインタ
CBasePlayer* CResult::m_pBasePlayer = NULL;		// Bplayerへのポインタ
const char* CResult::m_apFileName[2] =
{
	"data\\TEXTURE\\resultUI\\result_000.png",
	"data\\TEXTURE\\resultUI\\result_001.png"
};

//=============================
// コンストラクタ
//=============================
CResult::CResult(MODE mode, int nScore, bool bClear) : CScene(mode)
{
	// 値のクリア
	m_pBG = NULL;
	m_bClear = bClear;
	m_nScore = nScore;
	m_fMove = 0.0f;
	m_nCounter = 0;
}

//=============================
// デストラクタ
//=============================
CResult::~CResult()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CResult::Init(void)
{
	// BGMの再生
	CSound* pSound = CManager::GetSound();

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
	}
	if (m_pRightPlayer == NULL)
	{ // 使用されていない場合
		m_pRightPlayer = CRightPlayer::Create(RPLAYER_POS, INIT_D3DVEC3);
	}

	if (m_pBG == NULL)
	{
		if (m_bClear == true)
		{ // ゲームクリア
			m_pBG = CObject3D::Create(D3DXVECTOR3(0.0f, 1.0f, 0.0f), INIT_D3DVEC3, COLOR_WHITE, 400.0f, 400.0f);
			m_pBG->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[0]));
			pSound->Play(CSound::BGM_GAMECLEAR);
			m_pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_GAMECLEAR, false, 0);
			m_pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_GAMECLEAR, false, 0);
			
			// ゲームクリア時の演出
			CManager::GetLight()->Clear();

			// 飾りをランダムで配置
			CDecoration::RandomGenerator();
		}
		else
		{ // ゲームオーバー
			m_pBG = CObject3D::Create(D3DXVECTOR3(0.0f, 1.0f, -125.0f), INIT_D3DVEC3, COLOR_WHITE, 150.0f, 75.0f);
			m_pBG->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[1]));
			pSound->Play(CSound::BGM_GAMEOVER);
			m_pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_GAMEOVER, false, 0);
			m_pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_GAMEOVER, false, 0);
			m_pLeftPlayer->SetPosition(D3DXVECTOR3(LPLAYER_POS.x + OVER_POSX, LPLAYER_POS.y, LPLAYER_POS.z));
			m_pRightPlayer->SetPosition(D3DXVECTOR3(RPLAYER_POS.x - OVER_POSX, RPLAYER_POS.y, RPLAYER_POS.z));
			m_pBasePlayer->SetPosition(BPLAYEROVER_POS);
			m_pBasePlayer->SetRotation(BPLAYER_ROT);
			
			// ゲームオーバー時の演出
			CEnemy::SetResult();
			CManager::GetLight()->Over();
		}
	}

	return E_FAIL;
}

//=============================
// 終了処理
//=============================
void CResult::Uninit(void)
{
	// 値のクリア
	m_pBG = NULL;
	m_pMeshField = NULL;		// メッシュフィールドへのポインタ
	m_pMeshWall = NULL;			// メッシュウォールへのポインタ
	m_pLeftPlayer = NULL;		// Lplayerへのポインタ
	m_pRightPlayer = NULL;		// Rplayerへのポインタ
	m_pBasePlayer = NULL;		// Bplayerへのポインタ
}

//=============================
// 更新処理
//=============================
void CResult::Update(void)
{
	if (m_bClear == true)
	{
		// クリア時の更新処理
		UpdateClear();
	}

	// 入力情報取得
	CInputKeyboard* pInpuutKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	// カウンター加算
	m_nCounter++;

	// ENTERキーで遷移
	CFade* pFade = CManager::GetFade();
	if ((pInpuutKeyboard->GetTrigger(DIK_RETURN) == true 
		|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_START) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true 
		|| CManager::GetInputMouse()->GetTrigger(CInputMouse::BUTTON_LEFT) == true	// 任意のキーが押された場合
		|| m_nCounter >= NEXT_MODE)	// 一定時間経過 
		&& CManager::GetFadeState() == CFade::STATE_FADENONE)
	{
		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_RANKING, CFade::STATE_FADEOUT, m_nScore);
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
void CResult::Draw(void)
{

}

//=============================
// クリア時の更新処理
//=============================
void CResult::UpdateClear(void)
{
	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = static_cast<CResult*>(CManager::GetScene())->GetLeftPlayer();
	CRightPlayer* pRightPlayer = static_cast<CResult*>(CManager::GetScene())->GetRightPlayer();

	// 自動回転を管理
	m_fMove += SPEED;
	m_fMove = AngleNormalize(m_fMove);

	// 移動量更新[Left]
	D3DXVECTOR3 move = INIT_D3DVEC3;
	move.x = sinf(m_fMove) * MOVE;
	move.y = 0.0f;
	move.z = cosf(m_fMove) * MOVE;
	pLeftPlayer->SetMove(move);
	D3DXVECTOR3 rot = INIT_D3DVEC3;
	rot.y = AngleNormalize(atan2f(-move.x, -move.z));
	pLeftPlayer->SetRotationDest(rot);

	// 移動量更新[Right]
	float fMove = AngleNormalize(m_fMove);
	move = INIT_D3DVEC3;
	move.x = sinf(fMove) * -MOVE;
	move.y = 0.0f;
	move.z = cosf(fMove) * -MOVE;
	pRightPlayer->SetMove(move);
	rot = INIT_D3DVEC3;
	rot.y = AngleNormalize(atan2f(-move.x, -move.z));
	pRightPlayer->SetRotationDest(rot);
}