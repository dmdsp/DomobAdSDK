//
//  DMAds.h
//  DMAdSDK
//
//  Created by 刘士林 on 2024/3/19.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "DMPrivacyConfig.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, DMAdBiddingCode) {
    DMAdBiddingCodeUnknown = 1001, // 未知
    DMAdBiddingCodeNoValidAd = 1002, // 无有效广告
    DMAdBiddingCodeNoValidParam = 1003, // 无有效参数（缺少必填字段）
    DMAdBiddingCodeNoValidSpec = 1004, // 无有效规格
    DMAdBiddingCodeTimeout = 1005, // 超时
    DMAdBiddingCodeExceptionResponse = 1006, // 异常响应
    DMAdBiddingCodeFloorPriceOvershoot = 2001, // 底价过高
    DMAdBiddingCodeLowMassFlow = 2002, // 低质量流量
    DMAdBiddingCodeHitCounterCheat = 2003, // 命中反作弊
    DMAdBiddingCodeBuyThroughOtherChannel = 2004 // 已通过其他渠道采买
};
typedef NS_ENUM(NSInteger, DMAdCreativeType) {
    DMAdCreativeTypeUnknown = 0, // 未知类型
    DMAdCreativeTypeImage = 1,   // 图片广告
    DMAdCreativeTypeVideo = 2    // 视频广告
};
typedef NS_ENUM(NSInteger, AdTemplateId) {
    AdTemplateIdSplash = 60002, // 开屏
    AdTemplateIdFeed = 20005, // 信息流
    AdTemplateIdBanner = 40001, // Banner
    AdTemplateIdInterstitial = 50001, // 插屏
    AdTemplateIdRewardVideoLand = 70001, // 激励视频-横屏
    AdTemplateIdRewardVideoPort = 10002 // 激励视频-竖屏
};
typedef NS_ENUM(NSInteger, DMAdCloseType) {
    DMAdCloseTypeSkipButton,   // 点击跳过关闭
    DMAdCloseTypeDetailButton,  // 点击详情之后关闭
    DMAdCloseTypeAutoClose      // 自动关闭
};
typedef void(^CompletionEvent)(BOOL success);
@class DMUnionModel;
@class DMUnionTrackerModel;

@interface DMAds : NSObject
@property(nonatomic,strong) DMUnionModel *ksModel, *gmModel, *iqModel, *configModel;

// 单例
+(instancetype)shareInstance;
/// 隐私配置，需在 initSDK 前调用
- (void)setPrivacyConfig:(DMPrivacyConfig *)config;
/// 初始化 SDK。appid 为媒体必传参数（服务端 Device.appid 预留字段 44）；传空串仍可初始化，但 DEBUG 下会告警
-(void)initSDKWithAppId:(NSString *)appId;
/// 初始化 SDK 并提前发起一次开屏预加载，冷启动广告展示速度更快，建议在适配器集成完善后使用。
-(void)initSDKOptimizedWithAppId:(NSString *)appId;
//聚合初始化
-(void)initUnionSDKCompletion:(CompletionEvent) completion;
//获取SDK版本号
-(NSString*)getSdkVersion;
//设备信息
-(NSString*)getSdkDevice;
//
-(NSString*)getUnionSdkTracker:(DMUnionTrackerModel *)unionTrackerModel templateId:(AdTemplateId)templateId;
/// 根据我方 slotID 获取 GroMore 竞价场景下的 ECPM 价格（单位：分），来源为服务端配置的 expandData 字段
- (long)getGromoreECPMForSlotID:(NSString *)slotID;
/// 切换到本地测试环境，所有请求指向 10.0.0.203:8181
- (void)switchToTestEnvironment;

@end

NS_ASSUME_NONNULL_END
