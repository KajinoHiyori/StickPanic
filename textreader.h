//========================================================
// 
// 外部ファイル読み込み処理[textreader.h]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
#ifndef _TEXT_READER_H_
#define _TEXT_READER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "motion.h"
#include "meshfield.h"

//=============================
// マクロ定義
//=============================
#define MAX_READMODEL	(16)	// 1度に読み込めるモデルの最大数
#define FILENAME_MAX	(128)	// ファイル名最大文字数
#define FIELDTYPE_MAX	(1)		// フィールドの種類

//=============================
// 外部ファイルクラス
//=============================
class CTextReader
{
public:
	CTextReader();
	~CTextReader();
	HRESULT Load(const char* pFileName);
	int GetNumModel(void) { return m_nNumModel; }
	D3DXVECTOR3 GetPosition(int nIdx) { return m_aPos[nIdx]; }
	D3DXVECTOR3 GetRotation(int nIdx) { return m_aRot[nIdx]; }
	char* GetFileName(int nIdx) { return &m_aFileName[nIdx][0]; }
	int GetParent(int nIdx) { return m_aParent[nIdx]; }
	CMotion::INFO GetInfo(int nIdx) { return m_aInfo[nIdx]; }
	char* GetFileNameField(int nIdx) { return &m_aFileNameField[nIdx][0]; }
	D3DXVECTOR3 GetPosField(int nIdx) { return m_aPosField[nIdx]; }

private:
	void ModelFileName(char* aStrCopy, int nIdx);
	void TextureFileName(char* aStrCopy, int nIdx);
	int LoadInt(char* aStrCopy);
	D3DXVECTOR3 LoadVector3(char* aStrCopy);
	int EndPartsSet(int nIdx);
	void DeleteTab(char* aStr, char* cCopy);
	void Judgment(char* aStr, char* cCopy);
	FILE* m_pFile;		// 読み込むファイル
	int m_nNumModel;	// モデル総数
	int m_nNumParts;	// パーツ数
	int m_aNumIdx[MAX_READMODEL];						// インデックス
	int m_aParent[MAX_READMODEL];						// 親のインデックス
	char m_aFileName[MAX_READMODEL][FILENAME_MAX];		// ファイル名
	D3DXVECTOR3 m_aPos[MAX_READMODEL];					// モデルのオフセット情報[位置]
	D3DXVECTOR3 m_aRot[MAX_READMODEL];					// モデルのオフセット情報[向き]
	CMotion::INFO m_aInfo[MAX_MOTION];					// モーション情報の設定
	char m_aFileNameField[FIELDTYPE_MAX][FILENAME_MAX];	// フィールドファイル名
	D3DXVECTOR3 m_aPosField[VERTEX];					// フィールド頂点座標
};

#endif // !_TEXT_READER_H_

