//========================================================
// 
// 生成UI処理[generatorUI.h]
// Author : Kajino Hiyori _Create2026/07/13
//
//========================================================
#ifndef _GENERATOR_UI_H_
#define	_GENERATOR_UI_H_
//=============================
// インクルードファイル
//=============================
#include "object3D.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CScene;	// シーンクラス

//=============================
// 生成UIクラス
//=============================
class CGeneratorUI : public CObject3D
{
public:
	// 生成UIの種類
	typedef enum
	{
		TYPE_LIGHTNING = 0,	// ライトニング
		TYPE_BOMB,		// ボム
		TYPE_RECOVER,	// 回復
		TYPE_STAR,		// 無敵
		TYPE_MAX
	}TYPE;
	static CGeneratorUI* Create(TYPE type, D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fDepth);
	CGeneratorUI(CObject::PRIORITY priority = PRIORITY_SHADOW);
	~CGeneratorUI();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(TYPE type, D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fDepth);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos, D3DXVECTOR3 rot, CScene* pScene);
	void SetType(TYPE type);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	D3DXMATRIX m_mtxWorld;	// ワールドマトリックス
	TYPE m_type;			// 生成UIの種類
	float m_fWidth;			// 大きさ[幅]
	float m_fDepth;			// 大きさ[奥行き]
	int m_nIdxTexture;		// テクスチャインデックス
	static const char* m_apFilename[TYPE_MAX];	// 共有テクスチャ
	static int m_nNumAll;	// 総数
};
#endif