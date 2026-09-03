//
//  VideoInfo.h
//  ImgotvInteractiveMediaAds
//
//  Created by Fang on 2017/2/24.
//  Copyright © 2017年 hunantv. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <MgtvInteractiveMediaAds/MGTVWrapper.h>


extern NSString *kMGADVideoSourceInfoAdParamsKey;
extern NSString *kMGADVideoSourceInfoVideoIdKey;
extern NSString *kMGADVideoSourceInfoClipIdKey;
extern NSString *kMGADVideoSourceInfoPreviewKey;

@interface MgMiVideoSourceInfo : NSObject

@property (nonatomic, strong) NSString  *adParams;
@property (nonatomic, strong) NSNumber  *videoId; //视频播放id
@property (nonatomic, strong) NSString  *pcUrl; //pc地址
@property (nonatomic, strong) NSNumber  *collectionId;//合集ID
@property (nonatomic, strong) NSNumber  *isAutoPlayNext;//是否联播
@property (nonatomic, strong) NSNumber  *branch;
@property (nonatomic, strong) NSNumber  *reload;
@property (nonatomic, strong) NSNumber  *isPreview;//1:试看


+ (MgMiVideoSourceInfo *)viedoSourceInfo:(NSDictionary *)videoInfo;


@end


//支持竞价的广告位初始化配置
@interface MGBiddingConfig : NSObject

@property (nonatomic, strong) NSString  *mid;
@property (nonatomic, strong) NSString  *pid;
@property (nonatomic, strong) NSString  *biddingToken;//渠道bidding token
@property (nonatomic, strong) NSString  *basePrice;//广告位底价,单位：分/cpm；
@property (nonatomic, assign) MGTVBiddingType biddingType;//默认，MGTVBiddingTypeAPP

@end
