//==========================================
// 
// ランキング処理[ranking.h]
// Author : Kajino Hiyori _Create2026/07/30
// 
//==========================================
#ifndef _RANKING_H_
#define _RANKING_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// 前方宣言
//=============================
class CRankingData;	// ランキングデータクラス
class CMeshField;	// メッシュフィールドクラス
class CMeshWall;	// メッシュウォールクラス
class CLeftPlayer;	// Lplayerクラス
class CRightPlayer;	// Rplayerクラス
class CBasePlayer;	// Bplayerクラス
class CTitleUI;		// タイトルUIクラス

//=============================
// ランキングクラス
//=============================
class CRanking : public CScene
{
public:
	CRanking(MODE mode, int nScore);
	~CRanking();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CMeshField* GetMeshField(void) { return m_pMeshField; }
	static CMeshWall* GetMeshWall(void) { return m_pMeshWall; }
	static CLeftPlayer* GetLeftPlayer(void) { return m_pLeftPlayer; }
	static CRightPlayer* GetRightPlayer(void) { return m_pRightPlayer; }
	static CBasePlayer* GetBasePlayer(void) { return m_pBasePlayer; }

private:
	CRankingData* m_pRankingData;	// ランキング情報
	static CMeshField* m_pMeshField;	// メッシュフィールドへのポインタ
	static CMeshWall* m_pMeshWall;		// メッシュウォールへのポインタ
	static CLeftPlayer* m_pLeftPlayer;	// Lplayerへのポインタ
	static CRightPlayer* m_pRightPlayer;	// Rplayerへのポインタ
	static CBasePlayer* m_pBasePlayer;		// Bplayerへのポインタ
	int m_nRanking;	// スコア受け渡し
	int m_nCounter;		// 次に遷移するまでの間隔をカウント
};
#endif