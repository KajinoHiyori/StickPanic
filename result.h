//==========================================
// 
// リザルト処理[result.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
#ifndef _RESULT_H_
#define _RESULT_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// 前方宣言
//=============================
class CObject3D;	// オブジェクト3Dクラス
class CRankingData;	// ランキングデータクラス
class CMeshField;	// メッシュフィールドクラス
class CMeshWall;	// メッシュウォールクラス
class CLeftPlayer;	// Lplayerクラス
class CRightPlayer;	// Rplayerクラス
class CBasePlayer;	// Bplayerクラス

//=============================
// リザルトクラス
//=============================
class CResult : public CScene
{
public:
	CResult(MODE mode, int nScore, bool bClear);
	~CResult();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CMeshField* GetMeshField(void) { return m_pMeshField; }
	static CMeshWall* GetMeshWall(void) { return m_pMeshWall; }
	static CLeftPlayer* GetLeftPlayer(void) { return m_pLeftPlayer; }
	static CRightPlayer* GetRightPlayer(void) { return m_pRightPlayer; }
	static CBasePlayer* GetBasePlayer(void) { return m_pBasePlayer; }
	bool GetClear(void) { return m_bClear; }

private:
	void UpdateClear(void);
	CObject3D* m_pBG;	// 背景の板ポリゴン
	static CMeshField* m_pMeshField;	// メッシュフィールドへのポインタ
	static CMeshWall* m_pMeshWall;		// メッシュウォールへのポインタ
	static CLeftPlayer* m_pLeftPlayer;	// Lplayerへのポインタ
	static CRightPlayer* m_pRightPlayer;	// Rplayerへのポインタ
	static CBasePlayer* m_pBasePlayer;		// Bplayerへのポインタ
	bool m_bClear;		// クリアフラグ[true : ゲームクリア / false : ゲームオーバー]
	int m_nScore;		// スコア情報
	float m_fMove;		// playerの移動量変更
	static const char* m_apFileName[2];	// 共有ファイル名
	int m_nCounter;		// 次に遷移するまでの間隔をカウント
};
#endif