//========================================================
// 
// 攻撃切り替えエリア処理[attackchanger.h]
// Author : Kajino Hiyori _Create2026/07/24
//
//========================================================
#ifndef _ATTACKCHANGER_H_
#define	_ATTACKCHANGER_H_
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

//=============================
// 攻撃切り替えエリアクラス
//=============================
class CAttackChanger : public CObject
{
public:
	// 攻撃切り替えエリアの種類
	typedef enum
	{
		TYPE_GREEN = 0,	// 緑
		TYPE_VIOLET,	// 紫
		TYPE_MAX
	}TYPE;

	static CAttackChanger* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight);
	CAttackChanger(CObject::PRIORITY priority = CObject::PRIORITY_CYLINDER);
	~CAttackChanger();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void Release(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	static int GetNumAll(void) { return m_nNumAll; }

private:
	void Changer(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer);
	void UpdateTutorial(void);
	void UpdateGame(void);
	D3DXVECTOR3 m_pos;	// 位置
	D3DXCOLOR m_col;	// 色
	TYPE m_type;		// 種類
	float m_fRadius;	// 半径
	float m_fHeight;	// 高度
	CMeshCylinder* m_pCylinder;	// シリンダー情報
	static int m_nNumAll;	// 総数
};

#endif