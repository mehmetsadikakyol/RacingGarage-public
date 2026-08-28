//
//  InAppPurchaseController.h
//  Football Craft
//
//  Created by Raster Studios on 01.12.2013.
//  Copyright (c) 2013 Raster Studios. All rights reserved.
//
//-----------InAppPurchaseController.h--------------

#import <Foundation/Foundation.h>

#import <StoreKit/StoreKit.h>

@class InAppPurchaseController;

@protocol InAppPurchaseControllerDelegate

- (void) purchaseController: (InAppPurchaseController *) controller didLoadInfo: (SKProduct *) products;

- (void) purchaseController: (InAppPurchaseController *) controller didFailLoadProductInfo: (NSError *) error;

- (void) purchaseController: (InAppPurchaseController *) controller didFinishPaymentTransaction: (SKPaymentTransaction *) transaction;

- (void) purchaseController: (InAppPurchaseController *) controller didFailPaymentTransactionWithError: (NSError *) error;

@end

@interface InAppPurchaseController : NSObject <SKProductsRequestDelegate, SKPaymentTransactionObserver>
{
    NSString   *strPurchaseId_;
    id <InAppPurchaseControllerDelegate>   delegate_;
	
	@public SKProduct *mProduct;
}

@property bool mProductTaken;
@property bool mSendBuyButtonEnableSignal;
@property bool mSendBuyButtonDisableSignal;
@property bool mSendBuyItemSignal;
@property bool mSendBuyCancelSignal;

@property(assign) id <InAppPurchaseControllerDelegate> delegate_;
@property(copy)     NSString    *strPurchaseId_;

- (void)    restorePurchases;
- (void)    loadProductsInfo;
- (void)    makePurchase: (SKProduct *) product;
- (BOOL) isPresentNonFinishedTransaction;

- (id) init : (NSString*) pid;

@end


