//==========================================
// 
// ランキングデータ処理[ranking_data.h]
// Author : Kajino Hiyori _Create2026/07/30
// 
//==========================================
#ifndef _RANKING_NUM_H_
#define	_RANKING_NUM_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define MAX_RANKING		(5)	// 外部ファイルに記録される最大数
#define RANKING_DIGIT	(8)	// ランキング桁数
#define RANING_HEIGHT	(20.0f)	// 隙間を空ける

//=============================
// 前方宣言
//=============================
class CNumber2D;	// 数字クラス[2D]

//=============================
// ランキングデータクラス
//=============================
class CRankingData : public CObject
{
public:
	CRankingData(CObject::PRIORITY priority = PRIORITY_UI);
	~CRankingData();
	static CRankingData* Create(int nScore, D3DXVECTOR3 posHead);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(int nScore, D3DXVECTOR3 posHead);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void SortScore(void);
	void SaveFile(void);
	void LoadFile(void);
	void Set(void);
	D3DXVECTOR3 m_posHead;	// 生成基準位置
	CNumber2D* m_apNumber[MAX_RANKING + 1][RANKING_DIGIT];	// 数字ポリゴン[プレイヤー自身のスコアも追加で表示]
	int m_aScore[MAX_RANKING + 1];	// スコア格納
	int m_nLatest;	// 最新のスコア
};
#endif