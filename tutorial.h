//==========================================
// 
// チュートリアル処理[tutorial.h]
// Author : Kajino Hiyori _Create2026/08/5
// 
//==========================================
#ifndef _TUTORIAL_H_
#define _TUTORIAL_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================
#define SETSTAGE	// ステージ配置
//#undef	SETSTAGE	// SETSTAGEを無効化
#define FANCE_AREA		(3400.0f)	// フェンスの位置
#define RAND_FIELD		((float)(rand () % (int)FANCE_AREA * 2) - FANCE_AREA)	// フィールド内範囲ランダム
#define GENERATOR		(D3DXVECTOR3(RAND_FIELD, 0.0f, RAND_FIELD))	// ランダム配置座標

//=============================
// 前方宣言
//=============================
class CMeshField;		// メッシュフィールドクラス
class CMeshWall;		// メッシュウォールクラス
class CLeftPlayer;		// Lplayerクラス
class CRightPlayer;		// Rplayerクラス
class CBasePlayer;		// Bplayerクラス
class CPlayerManager;	// プレイヤー情報クラス
class CTriangle;		// トライアングルクラス
class CLRLength;		// LR間の距離表示クラス
class CTimer;			// タイマークラス
class CScore;			// スコアクラス
class CGameUI;			// ゲームUIクラス
class CTutorialUI;		// チュートリアルUIクラス

//=============================
// ゲームクラス
//=============================
class CTutorial : public CScene
{
public:
	// ゲームの状態
	typedef enum 
	{
		STATE_NONE = 0,	// 初期化
		STATE_START,	// 開始待ち
		STATE_GAMING,	// ゲーム中
		STATE_CLEAR,	// クリア
		STATE_LOSER,	// 失敗
		STATE_MAX
	}STATE;

	CTutorial(MODE mode);
	~CTutorial();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetState(STATE state) { m_state = state; }
	STATE GetState(void) { return m_state; }
	static CMeshField* GetMeshField(void) { return m_pMeshField; }
	static CMeshWall* GetMeshWall(void) { return m_pMeshWall; }
	static CLeftPlayer* GetLeftPlayer(void) { return m_pLeftPlayer; }
	static CRightPlayer* GetRightPlayer(void) { return m_pRightPlayer; }
	static CBasePlayer* GetBasePlayer(void) { return m_pBasePlayer; }
	static CPlayerManager* GetPlayerManager(void) { return m_pPlayerManager; }
	static CTriangle* GetTriangle(void) { return m_pTriangle; }
	static CLRLength* GetLRLength(void) { return m_pLRLength; }
	static CTimer* GetTimer(void) { return m_pTimer; }
	static CScore* GetScore(void) { return m_pScore; }
	static CGameUI* GetGameUI(void) { return m_pGameUI; }
	static CTutorialUI* GetTutorialUI(void) { return m_pTutorialUI; }
	static void DestroyLeftPlayer(void) { m_pLeftPlayer = NULL; }
	static void DestroyRightPlayer(void) { m_pRightPlayer = NULL; }
	static void DestroyBasePlayer(void) { m_pBasePlayer = NULL; }
	static void DestroyTriangle(void) { m_pTriangle = NULL; }

private:
	void Generator(void);
	static CMeshField* m_pMeshField;		// メッシュフィールドへのポインタ
	static CMeshWall* m_pMeshWall;			// メッシュウォールへのポインタ
	static CLeftPlayer* m_pLeftPlayer;		// Lplayerへのポインタ
	static CRightPlayer* m_pRightPlayer;	// Rplayerへのポインタ
	static CBasePlayer* m_pBasePlayer;		// Bplayerへのポインタ
	static CPlayerManager* m_pPlayerManager;	// プレイヤー情報へのポインタ
	static CTriangle* m_pTriangle;			// トライアングルへのポインタ
	static CLRLength* m_pLRLength;			// LR間の距離へのポインタ
	static CTimer* m_pTimer;				// 時計へのポインタ
	static CScore* m_pScore;				// スコアへのポインタ
	static CGameUI* m_pGameUI;				// ゲームUIへのポインタ
	static CTutorialUI* m_pTutorialUI;		// チュートリアルUIへのポインタ
	STATE m_state;			// 状態管理
};
#endif