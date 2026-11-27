//========================================================
// 
// 外部ファイル読み込み処理[textreader.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "textreader.h"

//=============================
// マクロ定義
//=============================
#define MAX_STRING			(2048)					// ローカル文字列の最大数
#define END_SCRIPT			("END_SCRIPT")			// END_SCRIPT
// キャラクター設定
#define SCRIPT				("SCRIPT")				// SCRIPT
#define NUM_MODEL			("NUM_MODEL")			// NUM_MODEL
#define MODEL_FILENAME		("MODEL_FILENAME")		// MODEL_FILENAME
#define CHARACTERSET		("CHARACTERSET")		// CHARACTERSET
#define NUM_PARTS			("NUM_PARTS")			// NUM_PARTS数
#define PARTSSET			("PARTSSET")			// PARTSSET
#define INDEX				("INDEX")				// INDEX
#define PARENT				("PARENT")				// PARENT
#define POS					("POS")					// POS
#define ROT					("ROT")					// ROT
#define END_PARTSSET		("END_PARTSSET")		// END_PARTSSET
#define END_CHARACTERSET	("END_CHARACTERSET")	// END_CHARACTERSET
// モーション設定
#define MOTIONSET			("MOTIONSET")			// MOTIONSET
#define END_MOTIONSET		("END_MOTIONSET")		// END_MOTIONSET
#define LOOP				("LOOP")				// LOOP
#define NUM_KEY				("NUM_KEY")				// NUM_KEY
#define KEYSET				("KEYSET")				// KEYSET
#define FRAME				("FRAME")				// FARME
#define KEYSET				("KEYSET")				// KEYSET
#define END_KEYSET			("END_KEYSET")			// END_KEYSET
#define KEY					("KEY")					// KEY
#define END_KEY				("END_KEY")				// END_KEY
// メッシュフィールド設定
#define FIELDSET			("FIELDSET")			// FIELDSET
#define END_FIELDSET		("END_FIELDSET")		// END_FIELDSET
#define TEXTURE_FILENAME	("TEXTURE_FILENAME")	// TEXTURE_FILENAME
// ステージ設定
#define STAGESET			("STAGESET")		// STAGESET
#define END_STAGESET		("END_STAGESET")	// END_STAGESET
#define SETOBJECT			("SETOBJECT")		// SETOBJECT
#define END_SETOBJECT		("END_SETOBJECT")		// END_SETOBJECT
#define TYPE				("TYPE")			// TYPE


//=============================
// コンストラクタ
//=============================
CTextReader::CTextReader()
{
	// 値のクリア
	m_pFile = NULL;		// 読み込むファイル
	m_nNumModel = 0;	// モデル総数
	m_nNumParts = 0;	// パーツ総数
	memset(&m_aNumIdx[0], 0, sizeof m_aNumIdx);		// インデックス
	for (int nClear = 0; nClear < MAX_READMODEL; nClear++)
	{
		memset(&m_aFileName[nClear][0], 0, sizeof(char) * FILENAME_MAX);	// ファイル名
	}
	memset(&m_aPos[0], 0, sizeof m_aPos);	// モデルのオフセット情報[位置]
	memset(&m_aRot[0], 0, sizeof m_aRot);	// モデルのオフセット情報[向き]
	memset(&m_aParent[0], 0, sizeof m_aParent);	// 親のインデックス
	memset(&m_aInfo[0], 0, sizeof m_aInfo);		// モーション情報
	for (int nClear = 0; nClear < FIELDTYPE_MAX; nClear++)
	{
		memset(&m_aFileNameField[nClear][0], 0, sizeof(char) * FILENAME_MAX);	// フィールドファイル名
	}
	memset(&m_aPosField[0], 0, sizeof m_aPosField);	// フィールド頂点情報
}

//=============================
// デストラクタ
//=============================
CTextReader::~CTextReader()
{
}

//=============================
// 読み込み処理
//=============================
HRESULT CTextReader::Load(const char* pFileName)
{
	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]

	int nCntModel = 0;	// モデルの総数を加算
	int nCntPatrs = 0;	// パーツ総数を加算
	int nCntMotion = 0;	// モーション総数を加算
	int nCntKey = 0;	// キー総数を加算
	int nCntVtx = 0;	// 頂点数を加算

	// ファイルを開く
	m_pFile = fopen(pFileName, "r");

	if (m_pFile == NULL)
	{ // 読み込みに失敗
		return E_FAIL;
	}

	do
	{
		// 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
		Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], END_SCRIPT) != NULL)
		{ // END_SCRIPTを読み込んだ
			bLoadEnd = true;
		}
		else if (strstr(&aStringCopy[0], SCRIPT) != NULL)
		{ // SCRIPTを読み込んだ
			
		}
		else if (strstr(&aStringCopy[0], NUM_MODEL) != NULL)
		{ // NUM_MODELを読み込んだ
			// モデル数を設定
			m_nNumModel = LoadInt(&aStringCopy[0]);
		}
		else if (strstr(&aStringCopy[0], MODEL_FILENAME) != NULL)
		{ // MODEL_FILENAMEを読み込んだ
			// ファイル名を設定
			ModelFileName(&aStringCopy[0], nCntModel);
			nCntModel++;
		}
		else if (strstr(&aStringCopy[0], CHARACTERSET) != NULL)
		{ // CHARACTERSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
				Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUM_PARTS) != NULL)
				{ // NUM_PARTSを読み込んだ
					m_nNumParts = LoadInt(&aString[0]);
				}
				else if (strstr(&aStringCopy[0], PARTSSET) != NULL)
				{ // PARTSSETを読み込んだ
					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
						Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], END_PARTSSET) != NULL)
						{ // END_PARTSSETを読み込んだ
							nCntPatrs++;	// 設定したパーツの最大数を加算
							break;
						}
						else if (strstr(&aStringCopy[0], INDEX) != NULL)
						{ // INDEXを読み込んだ
							m_aNumIdx[nCntPatrs] = LoadInt(&aString[0]);
						}
						else if (strstr(&aStringCopy[0], PARENT) != NULL)
						{ // PARENTを読み込んだ
							m_aParent[nCntPatrs] = LoadInt(&aStringCopy[0]);
						}
						else if (strstr(&aStringCopy[0], POS) != NULL)
						{ // POSを読み込んだ
							m_aPos[nCntPatrs] = LoadVector3(&aStringCopy[0]);
						}
						else if (strstr(&aStringCopy[0], ROT) != NULL)
						{ // ROTを読み込んだ
							m_aRot[nCntPatrs] = LoadVector3(&aStringCopy[0]);
						}
					}
				}
				else if (strstr(&aStringCopy[0], END_CHARACTERSET) != NULL)
				{ // END_CHARACTERSETを読み込んだ
					break;
				}
			}
		}
		else if (strstr(&aStringCopy[0], MOTIONSET) != NULL)
		{ // MOTIONSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
				Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], END_MOTIONSET) != NULL)
				{ // END_MOTIONSETを読み込んだ
					nCntMotion++;
					nCntKey = 0;
					break;
				}
				else if (strstr(&aStringCopy[0], LOOP) != NULL)
				{ // LOOPを読み込んだ
					int nLoop = LoadInt(&aStringCopy[0]);
					switch (nLoop)
					{
					case 0:	// ループなし
						m_aInfo[nCntMotion].bLoop = false;
						break;

					case 1:	// ループあり
						m_aInfo[nCntMotion].bLoop = true;
						break;

					default:	// エラー

						break;
					}
				}
				else if (strstr(&aStringCopy[0], NUM_KEY) != NULL)
				{ // NUM_KEYを読み込んだ
					m_aInfo[nCntMotion].nNumKey = LoadInt(&aStringCopy[0]);
				}
				else if (strstr(&aStringCopy[0], KEYSET) != NULL)
				{ // KEYSETを読み込んだ
					nCntModel = 0;	// モデル数のクリア

					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
						Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], END_KEYSET) != NULL)
						{ // END_KEYSETを読み込んだ
							nCntKey++;	// キー数の加算
							break;
						}
						else if (strstr(&aStringCopy[0], FRAME) != NULL)
						{ // FRAMEを読み込んだ
							m_aInfo[nCntMotion].aKeyInfo[nCntKey].nFrame = LoadInt(&aStringCopy[0]);
						}
						else if (strstr(&aStringCopy[0], KEY) != NULL)
						{ // KEYを読み込んだ
							while (1)
							{
								// 文字列のクリア
								memset(&aString[0], 0, sizeof aString);
								memset(&aStringCopy[0], 0, sizeof aStringCopy);

								// 読み込んだ行の文字列判定
								fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
								Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

								if (strstr(&aStringCopy[0], END_KEY) != NULL)
								{ // END_KEYを読み込んだ
									nCntModel++;	// モデル数の加算
									break;
								}
								else if (strstr(&aStringCopy[0], POS) != NULL)
								{ // POSを読み込んだ
									D3DXVECTOR3 pos = LoadVector3(&aStringCopy[0]);
									m_aInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fPosX = pos.x;
									m_aInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fPosY = pos.y;
									m_aInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fPosZ = pos.z;
								}
								else if (strstr(&aStringCopy[0], ROT) != NULL)
								{ // ROTを読み込んだ
									D3DXVECTOR3 rot = LoadVector3(&aStringCopy[0]);
									m_aInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fRotX = rot.x;
									m_aInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fRotY = rot.y;
									m_aInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fRotZ = rot.z;
								}
							}
							
						}
					}
				}

			}
		}
		else if (strstr(&aStringCopy[0], TEXTURE_FILENAME) != NULL)
		{
			// ファイル名を設定
			TextureFileName(&aStringCopy[0], nCntModel);
		}
		else if (strstr(&aStringCopy[0], FIELDSET) != NULL)
		{ // FIELDSETを読み込んだ
			nCntVtx = 0;
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
				Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], END_FIELDSET) != NULL)
				{ // END_FIELDSETを読み込んだ
					break;
				}
				else if (strstr(&aStringCopy[0], POS) != NULL)
				{ // POSを読み込んだ
					m_aPosField[nCntVtx] = LoadVector3(&aStringCopy[0]);
					nCntVtx++;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(m_pFile);

	return S_OK;
}

//=============================
// モデルのファイル名を読み込む
//=============================
void CTextReader::ModelFileName(char* aStrCopy, int nIdx)
{
	char aStringTab[MAX_STRING];	// ローカルで文字列を格納[コピー]
	memset(&aStringTab[0], 0, sizeof aStringTab);

	// ファイル名の獲得
	DeleteTab(aStrCopy, aStringTab);	// Tabを削除

	char* pLoad = NULL;
	if ((pLoad = strchr(aStringTab, '=')) == NULL)
	{
		// =の位置を獲得
	}

	// 正式に情報を読み取れた場合
	char aFileName[FILENAME_MAX];
	if (sscanf(pLoad + 1, "%s", &aFileName[0]) != EOF)
	{ // 受け取ったファイル名を文字列に変換
		const char* pFileName = &aFileName[0];
		int nLength = strlen(pFileName);
		for (int nChar = 0; nChar < nLength; nChar++, pFileName++)
		{ // ファイル名の格納
			m_aFileName[nIdx][nChar] = *pFileName;
		}
	}
}

//=============================
// テクスチャファイル名を読み込む
//=============================
void CTextReader::TextureFileName(char* aStrCopy, int nIdx)
{
	char aStringTab[MAX_STRING];	// ローカルで文字列を格納[コピー]
	memset(&aStringTab[0], 0, sizeof aStringTab);

	// ファイル名の獲得
	DeleteTab(aStrCopy, aStringTab);	// Tabを削除

	char* pLoad = NULL;
	if ((pLoad = strchr(aStringTab, '=')) == NULL)
	{
		// =の位置を獲得
	}

	// 正式に情報を読み取れた場合
	char aFileName[FILENAME_MAX];
	if (sscanf(pLoad + 1, "%s", &aFileName[0]) != EOF)
	{ // 受け取ったファイル名を文字列に変換
		const char* pFileName = &aFileName[0];
		int nLength = strlen(pFileName);
		for (int nChar = 0; nChar < nLength; nChar++, pFileName++)
		{ // ファイル名の格納
			m_aFileNameField[nIdx][nChar] = *pFileName;
		}
	}
}


//=============================
// int型の読み込み
//=============================
int CTextReader::LoadInt(char* aStrCopy)
{
	// 数値の獲得
	char* pLoad = NULL;
	int nNum = 0;
	if ((pLoad = strchr(aStrCopy, '=')) == NULL)
	{ // =の位置を獲得
	}

	// 正式に情報を読み取れた場合
	if (sscanf(pLoad + 1, "%d", &nNum) != EOF)
	{ // =以降に保存されている数値を設定
		return nNum;
	}

	return 0;
}

//=============================
// D3DXVECTOR3型の読み込み
//=============================
D3DXVECTOR3 CTextReader::LoadVector3(char* aStrCopy)
{
	// 数値の獲得
	char* pLoad = NULL;	
	if ((pLoad = strchr(aStrCopy, '=')) == NULL)
	{ // =の位置を獲得
	}

	// 正式に情報を読み取れた場合
	float floatX = 0.0f;
	float floatY = 0.0f;
	float floatZ = 0.0f;
	if (sscanf(pLoad + 1, "%f %f %f", &floatX, &floatY, &floatZ) != EOF)
	{ // =以降に保存されている数値を設定
		return D3DXVECTOR3(floatX, floatY, floatZ);
	}

	return INIT_D3DVEC3;
}

//=============================
// END_PARTSSETの読み込み
//=============================
int CTextReader::EndPartsSet(int nIdx)
{
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aStringTab[MAX_STRING];	// ローカルで文字列を格納[コピー]

	while (1)
	{
		memset(&aString[0], 0, sizeof aString);	// 文字列のクリア
		memset(&aStringCopy[0], 0, sizeof aStringCopy);	// 文字列のクリア
		memset(&aStringTab[0], 0, sizeof aStringTab);	// 文字列のクリア

		// 読み込んだ行にEND_PARTSSETが含まれているかを判定
		fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
		Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り
		if (strstr(&aStringCopy[0], END_PARTSSET) != NULL)
		{ // END_PARTSSETを読み込んだ
			nIdx++;	// 設定したパーツの最大数を加算
			return nIdx;
		}
	}
}

#if 0
//=============================
// MOTIONSETの読み込み
//=============================
void CTextReader::MotionSet(int nIdx)
{
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aStringTab[MAX_STRING];	// ローカルで文字列を格納[コピー]

	while (1)
	{
		memset(&aString[0], 0, sizeof aString);	// 文字列のクリア
		memset(&aStringCopy[0], 0, sizeof aStringCopy);	// 文字列のクリア
		memset(&aStringTab[0], 0, sizeof aStringTab);	// 文字列のクリア

		// 読み込んだ行にCHARACTERSETが含まれているかを判定
		fgets(&aString[0], MAX_STRING, m_pFile);	// 1行読み込む
		Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], MOTIONSET) != NULL)
		{ // CHARACTERSETを読み込んだ
			break;
		}
	}
}
//=============================
// LOOPの読み込み
//=============================
void CTextReader::Loop(int nIdx)
{

}
#endif

//=============================
// 有効文字の連結
//=============================
void CTextReader::Judgment(char* aStr, char* cCopy)
{
	char aLocalCopy[MAX_STRING];	// ローカルで情報を格納
	memset(&aLocalCopy[0], 0, sizeof aLocalCopy);
	int nLength = 0;

	while (1)
	{
		if (*aStr == '#' || strcmp(aStr, "\0") == 0)
		{ // # or NULL文字が読み込まれる
			break;
		}
		else if (*aStr == 0x3000 || strcmp(aStr, "\n") == 0 || strcmp(aStr, "\t") == 0)
		{ // 全角スペース or 改行 or Tabスペースが読み込まれる
			aStr++;	// 文字列を進める
			continue;
		}
		else
		{
			aLocalCopy[nLength] = *aStr;
			nLength++;
			aStr++;
		}
	};

	// コピー先に文字列を設定
	strcpy(cCopy, &aLocalCopy[0]);
}

//=============================
// 有効文字の連結[tab空白削除]
//=============================
void CTextReader::DeleteTab(char* aStr, char* cCopy)
{
	char aLocalCopy[MAX_STRING];	// ローカルで情報を格納
	memset(&aLocalCopy[0], 0, sizeof aLocalCopy);
	memset(cCopy, 0, sizeof cCopy);
	int nLength = 0;

	while (1)
	{
		if (*aStr == '#' || strcmp(aStr, "\0") == 0 || *aStr == '\t')
		{ // # or NULL文字or Tabスペースが読み込まれる
			break;
		}
		else if (*aStr == 0x3000 || strcmp(aStr, "\n") == 0)
		{ // 全角スペース or 改行 が読み込まれる
			break;
		}
		else
		{
			aLocalCopy[nLength] = *aStr;
			nLength++;
			aStr++;
		}
	};

	// コピー先に文字列を設定
	strcpy(cCopy, &aLocalCopy[0]);
}