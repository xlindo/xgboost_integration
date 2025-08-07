#include <iostream>
#include <vector>
#include <xgboost/c_api.h>

// Check if XGBoost call is successful
void check_xgboost_call(int result) {
    if (result != 0) {
        std::cerr << "XGBoost C API Error: " << XGBGetLastError() << std::endl;
        exit(1);
    }
}

int main() {
    std::cout << "--- Running XGBoost C API Example ---" << std::endl;

    // 1. Create a simple dataset
    // Feature matrix (3 samples, 2 features)
    std::vector<float> features = {
        1.0f, 2.0f,   // sample 1
        1.5f, 2.5f,   // sample 2
        10.0f, 12.0f  // sample 3
    };
    // Labels
    std::vector<float> labels = {0.0f, 0.0f, 1.0f};

    // 2. Load data into DMatrix
    DMatrixHandle dtrain;
    check_xgboost_call(XGDMatrixCreateFromMat(features.data(), 3, 2, -1, &dtrain));
    check_xgboost_call(XGDMatrixSetFloatInfo(dtrain, "label", labels.data(), labels.size()));

    std::cout << "--- Data loaded into DMatrix ---" << std::endl;

    // 3. Create Booster (learner)
    BoosterHandle booster;
    DMatrixHandle dmatrices[] = {dtrain};
    check_xgboost_call(XGBoosterCreate(dmatrices, 1, &booster));

    std::cout << "--- Booster created ---" << std::endl;

    // 4. Set parameters
    check_xgboost_call(XGBoosterSetParam(booster, "objective", "binary:logistic"));
    check_xgboost_call(XGBoosterSetParam(booster, "eta", "0.1")); // learning rate

    // 5. Train model (1 iteration)
    std::cout << "--- Training for 1 round ---" << std::endl;
    for (int i = 0; i < 1; ++i) {
        check_xgboost_call(XGBoosterUpdateOneIter(booster, i, dtrain));
    }
    std::cout << "--- Training complete ---" << std::endl;

    // 6. Prepare test data and make predictions
    std::vector<float> test_features = {
        1.2f, 2.2f,   // expected close to 0
        11.0f, 13.0f  // expected close to 1
    };
    DMatrixHandle dtest;
    check_xgboost_call(XGDMatrixCreateFromMat(test_features.data(), 2, 2, -1, &dtest));

    bst_ulong out_len;
    const float* predictions;
    check_xgboost_call(XGBoosterPredict(booster, dtest, 0, 0, 0, &out_len, &predictions));

    std::cout << "--- Predictions ---" << std::endl;
    for (bst_ulong i = 0; i < out_len; ++i) {
        std::cout << "Prediction for sample " << i << ": " << predictions[i] << std::endl;
    }

    // 7. Free resources
    check_xgboost_call(XGBoosterFree(booster));
    check_xgboost_call(XGDMatrixFree(dtrain));
    check_xgboost_call(XGDMatrixFree(dtest));

    std::cout << "--- XGBoost C API Example Finished Successfully ---" << std::endl;

    return 0;
}
