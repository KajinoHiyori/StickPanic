//========================================================
// 
// プレイヤープロトコル[player_protocol.h]
// Author : Kajino Hiyori _Create2026/07/03
//
//========================================================
#ifndef _PLAYER_PROTOCOL_H_
#define _PLAYER_PROTOCOL_H_

//=============================
// マクロ定義
//=============================
#define ENABLE_MAPEDITER	// マップ生成
#undef	ENABLE_MAPEDITER	// ENABLE_MAPEDITER定義を無効化
#define ENABLE_CROSS	// プレイヤー間の交差を無効化
//#undef	ENABLE_CROSS	// ENABLE_CROSSを無効化
#define ENABLE_DAMAGE		// ダメージを受ける
//#undef	ENABLE_DAMAGE		// ENABLE_DAMAGEを無効化
#define ENEBLE_SWITCHING	// 衝突で攻撃タイプ変更
//#undef	ENEBLE_SWITCHING	// ENEBLE_SWITCHINGを無効化
#define ENABLE_PLAYERMANAGER	// プレイヤーマネージャーを使用
//#undef	ENABLE_PLAYERMANAGER	// ENABLE_PLAYERMANAGERを無効化
#define NUM_PLAYABLEPLAYER		(2)		// 操作可能なプレイヤー数
#define JUMP					(20.0f)				// ジャンプ
#define CORRECTION_ROT			(0.2f)				// 回転の減衰係数
#define CORRECTION_MOVE			(0.1f)				// 移動の減衰係数
#define RIGHT					(D3DX_PI / 2)					// 右を向く
#define LEFT					(-(D3DX_PI / 2))				// 左を向く
#define BACK					(D3DX_PI)						// 後ろを向く
#define FRONT					(0.0f)							// 正面を向く
#define RIGHT_BACK				(D3DX_PI / 4 + D3DX_PI / 2)		// 右後ろ
#define RIGHT_FRONT				(D3DX_PI / 4)					// 右手前
#define LEFT_BACK				(-(D3DX_PI / 4 + D3DX_PI / 2))	// 左後ろ
#define LEFT_FRONT				(-(D3DX_PI / 4))				// 左手前
#define SHADOW_WIDTH			(20.0f)			// 影のサイズ
#define SHADOW_DEPTH			(20.0f)			// 影のサイズ
#define SHADOW_BASE				(40.0f)			// 基点の影サイズ
#define SPEED					(1.0f)			// 移動速度
#define TRIANGLE_RANGE			(2700.0f)		// 3辺の合計値
#define FRAME					(10)			// ブレンドフレーム
#define ENABLE_KNOCKBACK_SPEED	(-2.5f)			// ノックバック速度
#define ENABLE_KNOCKBACK_JUMP	(5.0f)			// ノックバックジャンプ
#define KNOCKBACK_COUNTER		(30)			// ノックバックカウンター
#define COLLISION_SIZE			(100.0f)		// 当たり判定
#define COLLISION_HEIGHT		(100.0f)		// 当たり判定[高さ]
#define COLLISION_BASE			(50.0f)			// 基点の当たり判定
#define COLLISION_BASEHEIGHT	(50.0f)			// 基点の当たり判定[高さ]
#define CANMOVE					(1.0f)			// -CANMOVE < m_move < CANMOVEの範囲でノックバック解除
#define LIFE_LR					(30.0f)		// 初期体力[LR]
#define LIFE_BASE				(100)		// 初期体力[Base]
#define CROSS_LENGTH			(250.0f)	// 交差判定
#define DISTANCE_MIN			(100.0f)	// 最小の距離
#define DAMAGE_TIME				(30)		// ダメージを受けたのちの無敵時間
#define STAR_TIME				(360)		// 無敵時間
#define GAUGE_POS				(D3DXVECTOR3(-(GAUGE_WIDTH * 0.5f), 130.0f, 0.0f))	// ゲージ表示位置[LR]
#define STARCOLOR_CHANGE		(0.005f)	// 無敵時の色変更
#define RECOVER_OVERHEAT		(0.5f)			// オーバーヒートからの復帰
#define RECOVER_ALWAYS			(0.005f)	// 回復速度
#define SWITCHING_INTERVAL		(60)		// 切り替え間隔
#define ATTACKTIME				(80)		// 攻撃時間
#define ATTACKEFFECT_LIFE		(2)			// 攻撃中のパーティクル寿命
#define SMOKE_START				(50)	// 煙の生成開始体力
#define SMOKE_MOVEY				(10)	// 煙の上昇速度ランダム値
#define SMOKE_MOVEYNIM			(0.5f)	// 煙の上昇速度最低値
#define SMOKE_INTERVAL			(SMOKE_START)	// 煙生成間隔
#define LR_SMOKE_START			(15)	// 煙の生成開始体力
#define LR_SMOKE_MOVEY			(2)	// 煙の上昇速度ランダム値
#define LR_SMOKE_MOVEYNIM		(0.5f)	// 煙の上昇速度最低値
#define LR_SMOKE_INTERVAL		(SMOKE_START)	// 煙生成間隔
#define B_PARTICLE_LIFE			(10)	// パーティクル処理
#define LR_PARTICLE_LIFE		(10)	// パーティクル処理
#define PARTICLE_POSY_LR		(50.0f)	// パーティクル高度設定
#define PARTICLE_POS_LR			(D3DXVECTOR3(m_pos.x, m_pos.y + PARTICLE_POSY_LR, m_pos.z))	// パーティクル生成位置[LR]
#define ATTACK_VIBRATION		(2000)	// 攻撃時のバイブレーション
#define DAMAGE_VIBRATION		(2000)	// 被弾時のバイブレーション
#define SMOKE_VIBRATION			(1000)	// 煙生成時のバイブレーション
#define OVERHEART_VIBRATION		(3000)	// オーバーヒート時のバイブレーション
#define CROSS_VIBRATION			(3000)	// 交差時のバイブレーション
#define DEATH_VIBRATION			(10000)	// 死亡時のバイブレーション
#define PRESSANIM_SIZE			(50.0f)	// 有効攻撃表示サイズ
#define PRESSANIM_POSY			(100.0f)	// 有効攻撃表示高度
#define PRESSANIM_DISTANCE		(100.0f)	// 有効攻撃表示距離
#define PRESSANIM_FRAME			(20)	// 有効攻撃表示フレーム
#define PRESSANIM_MAXANIM		(2)		// 有効攻撃表示コマ数
#define PRESSANIM_TEX_WIDTH		(1.0f / (float)PRESSANIM_MAXANIM)	// テクスチャ幅
#define PRESSANIM_TEX_HEIGHT	(1.0f)		// テクスチャ高さ
#define CROSSBASE_LENGTH		(200.0f)	// Bplayerとの距離判定
#endif // _PLAYER_PROTOCOL_H_