//==========================================
// 
// ランキングデータ処理[ranking_data.h]
// Author : Kajino Hiyori _Create2026/07/30
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "ranking_data.h"
#include "number2D.h"

//=============================
// マクロ定義
//=============================
#define RESULT_FILE		("data\\SCRIPTS\\ranking.bin")	// ランキングデータの出力先

//=============================
// コンストラクタ
//=============================
CRankingData::CRankingData(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_posHead = INIT_D3DVEC3;
	for (int nCntRanking = 0; nCntRanking < MAX_RANKING + 1; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < RANKING_DIGIT; nCntDigit++)
		{
			m_apNumber[nCntRanking][nCntDigit] = NULL;
		}
	}
	memset(&m_aScore[0], 0, sizeof m_aScore);
}

//=============================
// デストラクタ
//=============================
CRankingData::~CRankingData()
{

}

//=============================
// ランキングデータ生成処理
//=============================
CRankingData* CRankingData::Create(int nScore, D3DXVECTOR3 posHead)
{
	CRankingData* pRankingData = NULL;
	if (pRankingData == NULL)
	{ // クリアに成功している場合
		pRankingData = new CRankingData;
		if (pRankingData != NULL)
		{ // 生成に成功
			pRankingData->Init(nScore, posHead);
			return pRankingData;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CRankingData::Init(int nScore, D3DXVECTOR3 posHead)
{
	// 今回のデータを格納
	m_nLatest = nScore;
	m_aScore[MAX_RANKING] = nScore;

	// 生成基準位置を設定
	m_posHead = posHead;

	// 外部ファイル情報読み取り
	LoadFile();

	// ランキングを並び替える
	SortScore();

	// 外部ファイル書き出し
	SaveFile();

	// 数字ポリゴンの用意
	Set();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CRankingData::Uninit(void)
{
	for (int nCntRanking = 0; nCntRanking < MAX_RANKING + 1; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < RANKING_DIGIT; nCntDigit++)
		{
			if (m_apNumber[nCntRanking][nCntDigit] != NULL)
			{ // 使用されている場合
				m_apNumber[nCntRanking][nCntDigit]->Uninit();
				delete m_apNumber[nCntRanking][nCntDigit];
				m_apNumber[nCntRanking][nCntDigit] = NULL;
			}
		}
	}

	// 自身の破棄
	Release();
}

//=============================
// 更新処理
//=============================
void CRankingData::Update(void)
{

}

//=============================
// 描画処理
//=============================
void CRankingData::Draw(void)
{
	for (int nCntRanking = 0; nCntRanking < MAX_RANKING + 1; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < RANKING_DIGIT; nCntDigit++)
		{
			if (m_apNumber[nCntRanking][nCntDigit] != NULL)
			{ // 使用されている場合
				m_apNumber[nCntRanking][nCntDigit]->Draw();
			}
		}
	}
}

//=============================
// 表示準備
//=============================
void CRankingData::Set(void)
{
	for (int nCntRanking = 0; nCntRanking < MAX_RANKING + 1; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < RANKING_DIGIT; nCntDigit++)
		{
			int TecU = 0;
			if (nCntDigit == RANKING_DIGIT - 1)
			{
				TecU = m_aScore[nCntRanking] % 10 / 1;
			}
			else
			{
				float fNumX = powf(static_cast <float>(10), static_cast <float>(RANKING_DIGIT - nCntDigit));		// 剰余算
				float fNumY = powf(static_cast <float>(10), static_cast <float>(RANKING_DIGIT - nCntDigit - 1));	// 除算
				TecU = m_aScore[nCntRanking] % static_cast<int>(fNumX) / static_cast<int>(fNumY);
			}
			
			// 数字ポリゴンの用意
			if (m_apNumber[nCntRanking][nCntDigit] == NULL)
			{
				m_apNumber[nCntRanking][nCntDigit] = CNumber2D::Create(D3DXVECTOR3(m_posHead.x + nCntDigit * NUMBER_WIDTH, m_posHead.y + nCntRanking * (NUMBER_HEIGHT + RANING_HEIGHT), m_posHead.z), TecU);
			
				// 自身と同じスコア&&0でない場合色を付ける
				if (m_aScore[nCntRanking] == m_aScore[MAX_RANKING] && m_aScore[nCntRanking] != 0)
				{
					m_apNumber[nCntRanking][nCntDigit]->SetColor(COLOR_ORANGE);
				}
				else
				{
					m_apNumber[nCntRanking][nCntDigit]->SetColor(COLOR_CYAN);
				}
			}
		}
	}
}

//=============================
// データ書き出し
//=============================
void CRankingData::SaveFile(void)
{
	FILE* pFile;
	// ファイルを開く
	pFile = fopen(RESULT_FILE, "wb");

	if (pFile != NULL)
	{ // ファイルが開けた場合
		// 外部ファイルに情報を書き出す
		fwrite(&m_aScore[0], sizeof(int), MAX_RANKING, pFile);
		fclose(pFile);
	}
}

//=============================
// 外部ファイル読み込み
//=============================
void CRankingData::LoadFile(void)
{
	FILE* pFile;
	// ファイルを開く
	pFile = fopen(RESULT_FILE, "rb");
	if (pFile != NULL)
	{ // ファイルが開けた場合
		// 外部ファイルから読み込む
		fread(&m_aScore[0], sizeof(int), MAX_RANKING, pFile);
		fclose(pFile);
	}
	else
	{
		for (int nCntRanking = 0; nCntRanking < MAX_RANKING; nCntRanking++)
		{
			m_aScore[nCntRanking] = 0;
		}
	}
}

//=============================
// スコアを並び換える
//=============================
void CRankingData::SortScore(void)
{
	int nSub = 0; // 判定用仮代入

	for (int nCount = 0; nCount < MAX_RANKING + 1; nCount++)
	{
		for (int nCount1 = 0; nCount1 < MAX_RANKING + 1; nCount1++)
		{
			if (m_aScore[nCount] > m_aScore[nCount1])
			{ // 先頭要素が判定中の要素より大きい場合、入れ替える
				nSub = m_aScore[nCount];				// 仮代入に先頭要素を代入
				m_aScore[nCount] = m_aScore[nCount1];	// 判定した数字を先頭要素に代入する
				m_aScore[nCount1] = nSub;				// 数値を戻す
			}
		}
	}
	m_aScore[MAX_RANKING] = m_nLatest;

	// データ書き出し
	SaveFile();
}