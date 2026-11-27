//========================================================
// 
// クレジットUI処理[creditUI.h]
// Author : Kajino Hiyori _Create2026/08/21
//
//========================================================
#ifndef _CREDIT_UI_H_
#define _CREDIT_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// 前方宣言
//=============================
class CObject3D;	// ポリゴン3Dクラス

//=============================
// クレジットUIクラス
//=============================
class CCreditUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_LOGO = 0,	// ロゴ
		TYPE_SOUND,		// BGM/SE
		TYPE_FONT,		// 文字
		TYPE_MAX
	}TYPE;

	CCreditUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CCreditUI();
	static CCreditUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateCredit(void);
	CObject3D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_GAME_UI_H_

