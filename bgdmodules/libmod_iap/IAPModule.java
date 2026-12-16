package org.libsdl.app;

import android.app.Activity;
import androidx.annotation.NonNull;
import androidx.annotation.Nullable;
import com.android.billingclient.api.*;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class IAPModule {
    private static Activity activity;
    private static BillingClient billingClient;
    private static boolean isConnected = false;

    // Events
    // en cola: con la app en pausa llegan varios seguidos (recompensa ganada y anuncio cerrado) y uno pisaba al otro
    private static final java.util.concurrent.ConcurrentLinkedQueue<Integer> events = new java.util.concurrent.ConcurrentLinkedQueue<>();
    public static final int EVENT_NONE = 0;
    public static final int EVENT_SETUP_OK = 1;
    public static final int EVENT_SETUP_FAIL = 2;
    public static final int EVENT_PURCHASE_OK = 3;
    public static final int EVENT_PURCHASE_CANCEL = 4;
    public static final int EVENT_PURCHASE_FAIL = 5;
    public static final int EVENT_CONSUME_OK = 6;
    public static final int EVENT_CONSUME_FAIL = 7;

    // Last purchase info
    private static final java.util.concurrent.ConcurrentLinkedQueue<String[]> bought = new java.util.concurrent.ConcurrentLinkedQueue<>();
    private static String lastSku = "";
    private static String lastToken = "";

    // Cache for SKU details (to get prices synchronously-ish)
    private static Map<String, ProductDetails> productDetailsMap = new java.util.concurrent.ConcurrentHashMap<>();

    // una sola consulta a la vez por producto, y los que Play no conoce (IAP_GET_PRICE puede llamarse en cada fotograma)
    private static final java.util.Set<String> asked = java.util.concurrent.ConcurrentHashMap.newKeySet();
    private static final java.util.Set<String> unknown = java.util.concurrent.ConcurrentHashMap.newKeySet();

    private static final String TAG = "IAPModule";

    public static void initialize(Activity act) {
        activity = act;
        android.util.Log.d(TAG, "IAPModule.initialize() called");

        PurchasesUpdatedListener purchasesUpdatedListener = (billingResult, purchases) -> {
            if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK && purchases != null) {
                for (Purchase purchase : purchases) {
                    handlePurchase(purchase);
                }
            } else if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.USER_CANCELED) {
                events.add(EVENT_PURCHASE_CANCEL);
            } else {
                events.add(EVENT_PURCHASE_FAIL);
            }
        };

        billingClient = BillingClient.newBuilder(activity)
                .setListener(purchasesUpdatedListener)
                .enablePendingPurchases(PendingPurchasesParams.newBuilder().enableOneTimeProducts().build())
                .enableAutoServiceReconnection()
                .build();

        connectToGooglePlay();
    }

    private static void connectToGooglePlay() {
        billingClient.startConnection(new BillingClientStateListener() {
            @Override
            public void onBillingSetupFinished(BillingResult billingResult) {
                if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK) {
                    isConnected = true;
                    events.add(EVENT_SETUP_OK);
                    android.util.Log.d(TAG, "Billing setup SUCCESS");
                    restorePurchases();
                } else {
                    events.add(EVENT_SETUP_FAIL);
                    android.util.Log.e(TAG, "Billing setup FAILED: " + billingResult.getResponseCode());
                }
            }

            @Override
            public void onBillingServiceDisconnected() {
                isConnected = false;
                // Try to restart connection later if needed
            }
        });
    }

    // Compras pagadas y sin consumir (app cerrada a mitad, pago pendiente ya aprobado): vuelven como PURCHASE_OK
    private static void restorePurchases() {
        QueryPurchasesParams params = QueryPurchasesParams.newBuilder()
                .setProductType(BillingClient.ProductType.INAPP).build();
        billingClient.queryPurchasesAsync(params, (billingResult, purchases) -> {
            if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK) {
                for (Purchase purchase : purchases) {
                    handlePurchase(purchase);
                }
            }
        });
    }

    public static int pollEvent() {
        String[] p;
        if (events.peek() != null && events.peek() == EVENT_PURCHASE_OK && (p = bought.poll()) != null) {
            lastSku = p[0];
            lastToken = p[1];
        }
        Integer e = events.poll();
        return e == null ? EVENT_NONE : e;
    }

    public static String getLastPurchaseSku() {
        return lastSku;
    }

    public static String getLastPurchaseToken() {
        return lastToken;
    }

    public static String getPrice(String sku) {
        // Since getPrice is synchronous in our API but async in Google,
        // we check cache first. If not found, we trigger a query but return "..."
        // This is a simplification. Ideally, user should call IAP_QUERY_PRODUCTS first.
        // For now, we try to return cached price or "Scanning..."

        if (productDetailsMap.containsKey(sku)) {
            ProductDetails detail = productDetailsMap.get(sku);
            // Billing v5/v6 structure:
            if (detail.getProductType().equals(BillingClient.ProductType.INAPP)) {
                if (detail.getOneTimePurchaseOfferDetails() != null) {
                    return detail.getOneTimePurchaseOfferDetails().getFormattedPrice();
                }
            }
        } else if (unknown.contains(sku)) {
            return "N/A";
        } else if (isConnected && asked.add(sku)) {
            querySkuDetails(sku, () -> {
                if (!productDetailsMap.containsKey(sku))
                    unknown.add(sku);
                asked.remove(sku);
            });
        }
        return "...";
    }

    private static void querySkuDetails(String sku) {
        querySkuDetails(sku, null);
    }

    private static void querySkuDetails(String sku, Runnable then) {
        if (!isConnected)
            return;

        List<QueryProductDetailsParams.Product> productList = new ArrayList<>();
        productList.add(
                QueryProductDetailsParams.Product.newBuilder()
                        .setProductId(sku)
                        .setProductType(BillingClient.ProductType.INAPP)
                        .build());

        QueryProductDetailsParams params = QueryProductDetailsParams.newBuilder()
                .setProductList(productList)
                .build();

        billingClient.queryProductDetailsAsync(params, (billingResult, result) -> {
            if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK) {
                for (ProductDetails pd : result.getProductDetailsList()) {
                    productDetailsMap.put(pd.getProductId(), pd);
                }
            }
            if (then != null)
                then.run();
        });
    }

    public static void purchase(String sku) {
        android.util.Log.d(TAG, "purchase() called with SKU: " + sku);

        if (!isConnected) {
            android.util.Log.e(TAG, "purchase() FAILED: not connected");
            events.add(EVENT_SETUP_FAIL);
            return;
        }

        if (productDetailsMap.containsKey(sku)) {
            launch(sku);
            return;
        }
        // sin los datos del producto todavia: pedirlos y comprar al llegar
        querySkuDetails(sku, () -> {
            if (productDetailsMap.containsKey(sku)) {
                activity.runOnUiThread(() -> launch(sku));
            } else {
                android.util.Log.e(TAG, "unknown product: " + sku);
                events.add(EVENT_PURCHASE_FAIL);
            }
        });
    }

    private static void launch(String sku) {
        List<BillingFlowParams.ProductDetailsParams> productDetailsParamsList = new ArrayList<>();
        productDetailsParamsList.add(
                BillingFlowParams.ProductDetailsParams.newBuilder()
                        .setProductDetails(productDetailsMap.get(sku))
                        .build());

        BillingFlowParams billingFlowParams = BillingFlowParams.newBuilder()
                .setProductDetailsParamsList(productDetailsParamsList)
                .build();

        billingClient.launchBillingFlow(activity, billingFlowParams);
    }

    private static void handlePurchase(Purchase purchase) {
        if (purchase.getPurchaseState() == Purchase.PurchaseState.PURCHASED) {
            bought.add(new String[] { purchase.getProducts().get(0), purchase.getPurchaseToken() });
            events.add(EVENT_PURCHASE_OK);

            // Acknowledge if not consumed (for non-consumables)
            if (!purchase.isAcknowledged()) {
                AcknowledgePurchaseParams acknowledgePurchaseParams = AcknowledgePurchaseParams.newBuilder()
                        .setPurchaseToken(purchase.getPurchaseToken())
                        .build();
                billingClient.acknowledgePurchase(acknowledgePurchaseParams, billingResult -> {
                });
            }
        }
    }

    public static void consume(String purchaseToken) {
        if (!isConnected)
            return;

        ConsumeParams consumeParams = ConsumeParams.newBuilder()
                .setPurchaseToken(purchaseToken)
                .build();

        billingClient.consumeAsync(consumeParams, (billingResult, purchaseTokenOut) -> {
            if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK) {
                events.add(EVENT_CONSUME_OK);
            } else {
                events.add(EVENT_CONSUME_FAIL);
            }
        });
    }
}
