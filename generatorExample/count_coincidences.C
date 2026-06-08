void count_coincidences(double threshold_keV = 1000) {

    const char* files[4] = {
        "Run00013_RAWSIGNAL_CosmicMuons_mfu_2025_david.root",
        "Run00014_RAWSIGNAL_CosmicMuons_mfu_2025_david.root",
        "Run00015_RAWSIGNAL_CosmicMuons_mfu_2025_david.root",
        "Run00016_RAWSIGNAL_CosmicMuons_mfu_2025_david.root"
    };
    double angles[4] = {0, 15, 30, 45};
    double cos2th[4] = {1.000, 0.933, 0.750, 0.500};

    printf("\n%-6s %-6s %-8s %-8s %-6s %-6s %-6s %-6s %-6s %-6s %-6s %-12s\n",
           "Angle","cos2","Entries","Events",
           "N0","N1","N2","N01","N02","N12","N012","N012/N0");
    printf("%-6s %-6s %-8s %-8s %-6s %-6s %-6s %-6s %-6s %-6s %-6s %-12s\n",
           "------","------","--------","--------",
           "------","------","------","------","------","------","------","------------");

    for (int ifile = 0; ifile < 4; ifile++) {

        TFile *f = TFile::Open(files[ifile], "READ");
        if (!f || f->IsZombie()) {
            printf("ERROR abriendo %s\n", files[ifile]);
            continue;
        }
        TTree *tree = (TTree*)f->Get("AnalysisTree");
        if (!tree) {
            printf("ERROR: no hay AnalysisTree\n");
            f->Close();
            continue;
        }

        Long64_t nEntries = tree->GetEntries();

        TLeaf *lEventID = tree->GetLeaf("eventID");
        TLeaf *lDetID   = tree->GetLeaf("totalEDepG4.first");
        TLeaf *lEdep    = tree->GetLeaf("totalEDepG4.second");

        if (!lEventID || !lDetID || !lEdep) {
            printf("ERROR: hojas no encontradas\n");
            f->Close();
            continue;
        }

        std::map<int, std::set<int>> eventDetectors;

        for (Long64_t i = 0; i < nEntries; i++) {
            tree->GetEntry(i);
            int evID = (int)lEventID->GetValue(0);
            int nDet = lDetID->GetLen();
            for (int j = 0; j < nDet; j++) {
                int    detIdx = (int)lDetID->GetValue(j);
                double edep   = lEdep->GetValue(j);
                if (edep > threshold_keV) {
                    eventDetectors[evID].insert(detIdx);
                }
            }
        }

        int N0=0, N1=0, N2=0;
        int N01=0, N02=0, N12=0, N012=0;
        int nEvents = (int)eventDetectors.size();

        for (auto& ev : eventDetectors) {
            bool has0 = ev.second.count(0) > 0;
            bool has1 = ev.second.count(1) > 0;
            bool has2 = ev.second.count(2) > 0;
            if (has0) N0++;
            if (has1) N1++;
            if (has2) N2++;
            if (has0 && has1) N01++;
            if (has0 && has2) N02++;
            if (has1 && has2) N12++;
            if (has0 && has1 && has2) N012++;
        }

        double ratio = (N0 > 0) ? (double)N012 / N0 : 0.0;

        printf("%-6.0f %-6.3f %-8lld %-8d %-6d %-6d %-6d %-6d %-6d %-6d %-6d %-12.4f\n",
               angles[ifile], cos2th[ifile], nEntries, nEvents,
               N0, N1, N2, N01, N02, N12, N012, ratio);

        f->Close();
    }
    printf("\n");
}
