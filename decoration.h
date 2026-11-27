//========================================================
// 
// 飾り付け処理[decoration.h]
// Author : Kajino Hiyori _Create2026/08/30
//
//========================================================
#ifndef _DECORATION_H_
#define	_DECORATION_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"

//=============================
// マクロ定義
//=============================
#define DECORATE_INTERVAL	(60)	// 飾り付けの生成間隔

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス

//=============================
// 障害物クラス
//=============================
class CDecoration : public CObjectX
{
public:
	// 障害物の種類
	typedef enum
	{
		TYPE_NONE = -1,	// 初期化[-1]
		TYPE_BALL,		// ボール
		TYPE_MAX
	}TYPE;

	// 書き出し用構造体定義
	typedef struct
	{
		TYPE type;	// 種類
		D3DXVECTOR3 pos;	// 位置
		D3DXVECTOR3 rot;	// 向き
	}SAVE;

	static CDecoration* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	CDecoration(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CDecoration();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static void RandomGenerator(void);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	D3DXCOLOR SetColor(void);
	void UpdateResult(void);
	void UpdateRanking(void);
	void UpdateCredit(void);
	static const char* m_apFileName[TYPE_MAX];	// 共有モデル名
	static int m_nNumAll;	// 総数
	TYPE m_type;	// 種類
	D3DXVECTOR3 m_move;	// 移動量
};

#endif