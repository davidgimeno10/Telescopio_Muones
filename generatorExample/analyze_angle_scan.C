#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"

void analyzeOne(const std::string& file, double angleDeg) {

    TFile* f = TFile::Open(file.c_str());

    if (!f || f->IsZombie()) {
        std::cout << "ERROR opening file: " << file << std::endl;
        return;
    }

    TTree* t = (TTree*) f->Get("AnalysisTree");

    if (!t) {
        std::cout << "ERROR: AnalysisTree not found in " << file << std::endl;
        return;
    }

    double angleRad = angleDeg * M_PI / 180.0;
    double cos2 = std::pow(std::cos(angleRad), 2);

    TH1D* hAll = new TH1D("hAll", "All detectors", 100, 0, 60000);
    TH1D* h0 = new TH1D("h0", "veto0", 100, 0, 60000);
    TH1D* h1 = new TH1D("h1", "veto1", 100, 0, 60000);
    TH1D* h2 = new TH1D("h2", "veto2", 100, 0, 60000);

    t->Draw("totalEDepG4.second>>hAll", "totalEDepG4.second>10000", "goff");
    t->Draw("totalEDepG4.second>>h0", "totalEDepG4.first==0 && totalEDepG4.second>10000", "goff");
    t->Draw("totalEDepG4.second>>h1", "totalEDepG4.first==1 && totalEDepG4.second>10000", "goff");
    t->Draw("totalEDepG4.second>>h2", "totalEDepG4.first==2 && totalEDepG4.second>10000", "goff");

    std::cout << angleDeg << "  "
              << cos2 << "  "
              << hAll->GetEntries() << "  "
              << hAll->GetMean() << "  "
              << h0->GetEntries() << "  "
              << h0->GetMean() << "  "
              << h1->GetEntries() << "  "
              << h1->GetMean() << "  "
              << h2->GetEntries() << "  "
              << h2->GetMean()
              << std::endl;

    delete hAll;
    delete h0;
    delete h1;
    delete h2;

    f->Close();
}

void analyze_angle_scan() {

    std::cout << "angle_deg  cos2  N_all  mean_all_keV  N_veto0  mean_veto0_keV  N_veto1  mean_veto1_keV  N_veto2  mean_veto2_keV" << std::endl;

    analyzeOne("Run00013_RAWSIGNAL_CosmicMuons_mfu_2025_david.root", 0);
    analyzeOne("Run00014_RAWSIGNAL_CosmicMuons_mfu_2025_david.root", 15);
    analyzeOne("Run00015_RAWSIGNAL_CosmicMuons_mfu_2025_david.root", 30);
    analyzeOne("Run00016_RAWSIGNAL_CosmicMuons_mfu_2025_david.root", 45);
}
