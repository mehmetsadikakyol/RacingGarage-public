//
//  InAppPurchaseController.m
//  Football Craft
//
//  Created by Raster Studios on 01.12.2013.
//  Copyright (c) 2013 Raster Studios. All rights reserved.
//
//-------   InAppPurchaseController.m-----------

#import "InAppPurchaseController.h"

@implementation InAppPurchaseController


//@synthesize strPurchaseId_;
//@synthesize delegate_;

- (id) init : (NSString*) pid

{
    
    if(self = [super init])
        
    {
        
        [ [SKPaymentQueue defaultQueue] addTransactionObserver: self];
        
        strPurchaseId_ = pid;
		
		self->mProduct = nil;
		
		self.mProductTaken = false;
		self.mSendBuyButtonEnableSignal = false;
		self.mSendBuyButtonDisableSignal = false;
		self.mSendBuyItemSignal = false;
        self.mSendBuyCancelSignal = false;
        

        
    }
    
    return self;
    
}

- (void) loadProductsInfo

{
    
    SKProductsRequest *request = [ [SKProductsRequest alloc] initWithProductIdentifiers: [NSSet setWithObject: strPurchaseId_]];
    
    [request setDelegate: self];
    
    [request start];
    
}

- (void) makePurchase: (SKProduct *) product

{
    
    if(![SKPaymentQueue canMakePayments])
        
    {
        
        [delegate_ purchaseController: self didFailPaymentTransactionWithError: [NSError errorWithDomain: @"payMentDomain" code: 123 userInfo: [NSDictionary dictionaryWithObject: @"can not make paiments" forKey: NSLocalizedDescriptionKey]]];
        
    }
    
    SKPayment *payment = [SKPayment paymentWithProduct: product];
    
    [ [SKPaymentQueue defaultQueue] addPayment: payment];
    
}

- (BOOL) isPresentNonFinishedTransaction

{
    
    NSArray *arrTransactions = [ [SKPaymentQueue defaultQueue] transactions];
    
    for(SKPaymentTransaction *transaction in arrTransactions)
        
    {
        
        if([transaction.payment.productIdentifier isEqualToString: strPurchaseId_])
            
        {
            
            if(transaction.transactionState == SKPaymentTransactionStatePurchasing)
                
            {
                
                return YES;
                
            }
            
            else if(transaction.transactionState == SKPaymentTransactionStateFailed)
                
            {
                
                [ [SKPaymentQueue defaultQueue] finishTransaction: transaction];
                
            }
            
        }
        
    }
    
    return NO;
    
}

- (void) restorePurchases
{
    [[SKPaymentQueue defaultQueue]restoreCompletedTransactions];
}

#pragma mark ---------------request delegate-----------------

- (void)requestDidFinish:(SKRequest *)request

{
    if (self->mProduct != nil)
    {
		self.mProductTaken = true;
        //[[SKPaymentQueue defaultQueue]restoreCompletedTransactions];
    }
}

- (void)request:(SKRequest *)request didFailWithError:(NSError *)error

{
    self.mProductTaken = false;
	self->mProduct = nil;
	self.mSendBuyButtonDisableSignal = true;
    [delegate_ purchaseController: self didFailLoadProductInfo: error];
    
}

- (void)productsRequest:(SKProductsRequest *)request didReceiveResponse:(SKProductsResponse *)response

{
    
    NSArray *invalidIdentifiers = [response invalidProductIdentifiers];
    
    NSArray *products = [response products];
    
    for(SKProduct *product in products)
        
    {
        
        NSString *strId = product.productIdentifier;
        
        if([strId isEqualToString: strPurchaseId_])
            
        {
            
            [delegate_ purchaseController: self didLoadInfo: product];
            
			self->mProduct = product;
            self.mSendBuyButtonEnableSignal = true;
            
            return;
            
        }
        
    }
    
    if([invalidIdentifiers count])
        
    {
        
        [delegate_ purchaseController: self didFailLoadProductInfo: [NSError errorWithDomain: @"purchaseDomain" code: 143 userInfo: [NSDictionary dictionaryWithObject: @"No Products found" forKey: NSLocalizedDescriptionKey]]];
        
    }
    
}

#pragma mark -------------------transaction observer-------------------

- (void)paymentQueue:(SKPaymentQueue *)queue updatedTransactions:(NSArray *)transactions

{
    
    for(SKPaymentTransaction *transaction in transactions)
        
    {
        
        SKPayment *payment = [transaction payment];
        
        if([payment.productIdentifier isEqualToString: strPurchaseId_])
            
        {
            
            if(transaction.transactionState == SKPaymentTransactionStatePurchased ||
               transaction.transactionState == SKPaymentTransactionStateRestored)//only for non consume
                
            {
                
                [delegate_ purchaseController: self didFinishPaymentTransaction: transaction];
                
                [queue finishTransaction: transaction];
				
				self.mSendBuyItemSignal = true;
                
            }
            
            else if(transaction.transactionState == SKPaymentTransactionStateFailed)
                
            {
                
                [delegate_ purchaseController: self didFailPaymentTransactionWithError: [NSError errorWithDomain: @"purchaseDomain" code: 1542 userInfo: nil]];
                
                [queue finishTransaction: transaction];
				
				self.mSendBuyCancelSignal = true;
                
            }
            
        }
        
    }
    
}

- (void)paymentQueue:(SKPaymentQueue *)queue removedTransactions:(NSArray *)transactions

{
  
}

- (void) dealloc

{
    
    [ [SKPaymentQueue defaultQueue] removeTransactionObserver: self];
    
}

@end