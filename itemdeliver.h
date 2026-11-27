//========================================================
// 
// アイテム運搬処理[item.h]
// Author : Kajino Hiyori _Create2026/07/14
//
//========================================================
#ifndef _ITEM_DELIVER_H_
#define	_ITEM_DELIVER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "item.h"
#include "generatorUI.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================

//=============================
// アイテム運搬クラス
//=============================
class CItemDeliver : public CObjectX
{
public:

	// アイテム運搬の状態
	typedef enum
	{
		STATE_DELIVER = 0,	// 運搬中
		STATE_RETURN,		// 帰還中
		STATE_MAX
	}STATE;

	static CItemDeliver* Create(D3DXVECTOR3 posDest, D3DXVECTOR3 rot, int nFrame, CItem::TYPE type);
	CItemDeliver(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CItemDeliver();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 posDest, D3DXVECTOR3 rot, int nFrame, CItem::TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetState(STATE state) { m_state = state; }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	void Release(void) { CObject::Release(); m_pGeneratorUI->Release(); m_pGeneratorUI = NULL; }

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	D3DXVECTOR3 m_posDest;	// 目的地
	STATE m_state;	// 状態
	int m_nFrame;		// 目的地に着くまでのフレーム数
	int m_nCounter;		// 到着までのカウンター
	CGeneratorUI* m_pGeneratorUI;	// 生成UIへのポインタ
	static int m_nNumAll;	// 総数
	static const char* m_pFileName;	// 共有モデル名
};

#endif