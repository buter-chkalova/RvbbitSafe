// engine_core.cpp - Neuro-Symbolic Engine Core
#include <windows.h>
#include "symbolic_reasoner.cpp"
#include "neural_anomaly_detector.cpp"
#include "../../common/rvbbit_common.h"

class NeuroSymbolicEngine {
public:
    bool Initialize() {
        reasoner.LoadRules("security_rules.conf");
        detector.Initialize();
        LogInfo(L"Neuro-Symbolic Engine online.");
        return true;
    }

    SecurityDecision Analyze(const ProcessBehavior& behavior) {
        float score = detector.PredictAnomalyScore(behavior.features);
        SecurityEvent event;
        if (score > 0.8f) {
            event.type = L"ANOMALY_DETECTED";
            event.severity = score;
        } else {
            event.type = L"NORMAL";
        }
        return reasoner.AnalyzeEvent(event);
    }

private:
    SymbolicReasoner reasoner;
    NeuralAnomalyDetector detector;
};