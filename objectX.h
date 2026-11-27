//========================================================
// 
// オブジェクトX処理[objectX.h]
// Author : Kajino Hiyori _Create2026/06/01
//
//========================================================
#ifndef _OBJECTX_H_
#define	_OBJECTX_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define MAX_MAT	(16)	// マテリアルの最大数

//=============================
// オブジェクトXクラス
//=============================
class CObjectX : public CObject
{
public:
	// モデルの色状態
	typedef enum
	{
		COLORTYPE_DEFAULT = 0,	// デフォルトの色を使用
		COLORTYPE_CHANGE,		// 色が変更されている
		COLORTYPE_MAX
	}COLORTYPE;

	CObjectX(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CObjectX();
	static CObjectX* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, const char* pFileName);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, const char* pFileName);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	void SetRotation(D3DXVECTOR3 rot) { m_rot = rot; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	D3DXVECTOR3 GetVtxMin(void) { return m_vtxMin; }
	D3DXVECTOR3 GetVtxMax(void) { return m_vtxMax; }
	static int GetNumAll(void) { return m_nNumAll; }
	void SetColor(COLORTYPE colType, D3DXCOLOR col = COLOR_WHITE) { m_colType = colType; m_col = col; }

private:
	static int m_nNumAll;	// 総数
	COLORTYPE m_colType;	// モデルの色状態
	D3DXMATRIX	m_mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3	m_pos;		// モデルの位置
	D3DXVECTOR3	m_rot;		// モデルの向き
	D3DXCOLOR m_col;		// モデルの色
	D3DXVECTOR3	m_vtxMin;	// モデルの大きさ(最小)
	D3DXVECTOR3	m_vtxMax;	// モデルの大きさ(最大)
	LPD3DXMESH			m_pMesh;				// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER		m_pBuffMat;				// マテリアルへのポインタ
	DWORD				m_dwNumMat;				// マテリアルの数
	int m_aIdxTexture[MAX_MAT];	// テクスチャのインデックスを格納
	int m_nCntInput;	// 入力時間を計測
};

#endif