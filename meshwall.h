//========================================================
// 
// メッシュウォール処理[meshwall.h]
// Author : Kajino Hiyori _Create2026/07/06
//
//========================================================
#ifndef _MESHWALL_H_
#define	_MESHWALL_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// メッシュウォールクラス
//=============================
class CMeshWall : public CObject
{
public:
	CMeshWall(CObject::PRIORITY priority = CObject::PRIORITY_MESH);
	~CMeshWall();
	static CMeshWall* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }

private:
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;	// 頂点バッファへのポインタ
	LPDIRECT3DINDEXBUFFER9 m_pIdxBuff;	// インデックスバッファへのポインタ
	D3DXMATRIX m_mtxWorld;				// ワールドマトリックス
	D3DXVECTOR3 m_pos;					// メッシュフィールドの位置
	D3DXVECTOR3 m_rot;					// メッシュフィールドの向き
	D3DXCOLOR	m_col;					// 色
	int m_nIdxTexture;					// テクスチャインデックス
	static const char* m_pFilename;			// 共有テクスチャ
};
#endif