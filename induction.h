//========================================================
// 
// 誘導エリア処理[induction.h]
// Author : Kajino Hiyori _Create2026/09/01
//
//========================================================
#ifndef _INDUCTION_H_
#define	_INDUCTION_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CMeshCylinder;	// メッシュシリンダークラス
class CLeftPlayer;		// Lplayerクラス
class CRightPlayer;		// Rplayerクラス
class CBasePlayer;		// Bplayerクラス

//=============================
// 誘導エリアクラス
//=============================
class CInduction : public CObject
{
public:
	// 誘導エリアの種類
	typedef enum
	{
		TYPE_CYAN = 0,	// 水色
		TYPE_ORANGE,	// オレンジ
		TYPE_YELLOW,	// 黄色
		TYPE_RED,		// 赤
		TYPE_MAX
	}TYPE;

	// TYPE_YELLOWの判定管理
	typedef enum
	{
		AREAIN_NONE = 0,	// 誰もいない
		AREAIN_LR,			// LRのどちらかがいる
		AREAIN_ALL,			// 全員いる
		AREAIN_BASE,		// Bのみいる
		AREAIN_MAX
	}AREA_IN;

	static CInduction* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight);
	CInduction(CObject::PRIORITY priority = CObject::PRIORITY_CYLINDER);
	~CInduction();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void Release(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	bool Collision(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer);
	AREA_IN CollisionYellow(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	D3DXVECTOR3 m_pos;	// 位置
	D3DXCOLOR m_col;	// 色
	TYPE m_type;		// 種類
	float m_fRadius;	// 半径
	float m_fHeight;	// 高度
	CMeshCylinder* m_pCylinder;	// シリンダー情報
	static int m_nNumAll;	// 総数
};

#endif