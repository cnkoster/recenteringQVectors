double Psi(double y, double x){ 
    return 1.0 * TMath::ATan2(y, x);
}

void doShiftCorrection(TString inputfilename = "/dcache/alice/nkoster/PhD/q-vectors/LHC24_PbPb_pass2/559575/AO2D5.root") {
    TFile *fin = TFile::Open(inputfilename.Data(),"READ");
  if(!fin) {
    printf("  +++ FILE %s not found!!!\n\n", inputfilename.Data());
    return;
  }

  TDirectoryFile *df = nullptr;

  TIter next(fin->GetListOfKeys());
  TKey *key;
  while ((key = (TKey*)next())) {
      if (key->GetClassName() == std::string("TDirectoryFile")) {
          df = (TDirectoryFile*)key->ReadObj();
          break;
      }
  }
  
  const char* df_name = df->GetName();
  if(!df){
      printf("Directory missing -> PLEASE CHECK FILE NAME!!! \n");
      return;
  }

  TTree* tree = (TTree*)df->Get("O2spzdc");
  if(!tree){
	  printf("  + tree O2spzdc is not there!!!\n");
	  return;
  }  

  Int_t nentries = (Int_t) tree->GetEntries();

  std::vector<const char*> sides = {"A", "C"};
  std::vector<const char*> coords = {"x", "y", "z"};
  std::vector<const char*> COORDS = {"X", "Y"};

  // HERE DEFINE THE HISTOS 
  TProfile3D* shiftprofileC = new TProfile3D("shiftprofileC", "shiftprofileC; Centrality(%); Side; nth-order", 100, 0, 100, 2, 0, 2, 10, 0, 10);
  TProfile3D* shiftprofileA = new TProfile3D("shiftprofileA", "shiftprofileA; Centrality(%); Side; nth-order", 100, 0, 100, 2, 0, 2, 10, 0, 10);

    std::vector<TH2D*> SPplaneA; 
    std::vector<TH2D*> SPplaneAplusC; 
    std::vector<TH2D*> SPplaneC; 
    std::vector<TH2D*> SPplaneAC; 
    std::vector<TProfile*> CosdPhi; 
    std::vector<TProfile*> SindPhi; 
    std::vector< TProfile*> QXA_QXC; 
    std::vector<TProfile*> QXA_QYC; 
    std::vector<TProfile*> QYA_QYC; 
    std::vector<TProfile*> QYA_QXC; 


std::vector<const char*> times = {"before", "after"};

for (const char* time : times) {

    TH2D* hSPplaneA = new TH2D(Form("hSPplaneA_%s", time), "SPplaneA; #Psi^{A}; Centrality(%)", 100, -3.15, 3.15, 90, 0, 90); 
    SPplaneA.push_back(hSPplaneA);
    
    TH2D* hSPplaneAplusC = new TH2D(Form("hSPplaneAplusC_%s", time), "SPplaneAplusC; #Psi^{A}-#Psi^{C}; Centrality(%)", 100, -3.15, 3.15, 90, 0, 90); 
    SPplaneAplusC.push_back(hSPplaneAplusC); 
    TH2D* hSPplaneC = new TH2D(Form("hSPplaneC_%s", time), "SPplaneC; #Psi^{C}; Centrality(%)", 100, -3.15, 3.15, 90, 0, 90); 
    SPplaneC.push_back(hSPplaneC); 

    TH2D* hSPplaneAC = new TH2D(Form("hSPplaneAC_%s", time), "SPplaneAC; #Psi^{A}; #Psi^{C}", 100, -3.15, 3.15, 100, -3.15, 3.15); 
    SPplaneAC.push_back(hSPplaneAC); 
    TProfile* hCosdPhi = new TProfile(Form("hCosdPhi_%s", time), "hCosdPhi; Centrality(%); #LT Cos( #Psi^{A}-#Psi^{C})#GT", 90,0,90); 
    CosdPhi.push_back(hCosdPhi); 
    TProfile* hSindPhi = new TProfile(Form("hSindPhi_%s", time), "hSindPhi; Centrality(%); #LT Sin( #Psi^{A}-#Psi^{C})#GT", 90,0,90); 
    SindPhi.push_back(hSindPhi); 
    TProfile* hQXA_QXC = new TProfile(Form("hQXA_QXC_%s", time), "QXA_QXC; Centrality(%); #LT X^{A}_{1} X^{C}_{1}#GT", 90,0,90); 
    QXA_QXC.push_back(hQXA_QXC); 
    TProfile* hQXA_QYC = new TProfile(Form("hQXA_QYC_%s", time), "QXA_QYC; Centrality(%); #LT X^{A}_{1} Y^{C}_{1}#GT", 90,0,90); 
    QXA_QYC.push_back(hQXA_QYC); 
    TProfile* hQYA_QYC = new TProfile(Form("hQYA_QYC_%s", time), "QYA_QYC; Centrality(%); #LT Y^{A}_{1} Y^{C}_{1}#GT", 90,0,90); 
    QYA_QYC.push_back(hQYA_QYC); 
    TProfile* hQYA_QXC = new TProfile(Form("hQYA_QXC_%s", time), "QYA_QXC; Centrality(%); #LT Y^{A}_{1} X^{C}_{1}#GT", 90,0,90); 
    QYA_QXC.push_back(hQYA_QXC); 

}

    printf("      Tree has %d entries\n\n", nentries);

    int   runnumber; 
    float cent; 
    float vx; 
    float vy; 
    float vz; 
    float qxA; 
    float qxC; 
    float qyA; 
    float qyC; 
    int   iteration; 
    int   step; 
    bool  isSelected; 
      
    tree->SetBranchAddress("fRunnumber", &runnumber);
    tree->SetBranchAddress("fCent", &cent);
    tree->SetBranchAddress("fVx", &vx);
    tree->SetBranchAddress("fVy", &vy);
    tree->SetBranchAddress("fVz", &vz);
    tree->SetBranchAddress("fQXA", &qxA);
    tree->SetBranchAddress("fQXC", &qxC);
    tree->SetBranchAddress("fQYA", &qyA);
    tree->SetBranchAddress("fQYC", &qyC);
    tree->SetBranchAddress("fIteration", &iteration);
    tree->SetBranchAddress("fStep", &step);
    tree->SetBranchAddress("fIsSelected", &isSelected);

    int it_out = 0; 
    int selectedEntries = 0;

    double psiZDCC = 0; 
    double psiZDCA = 0; 

    for(Int_t iev=0; iev<nentries; iev++){
   
    tree->GetEntry(iev);  
    // fill calibration thnsparse 
    if(iev==0) it_out = iteration; 

    if(!isSelected) continue; 
    // if(selectedEntries % 100000 == 0 ) std::cout<<"Processing..." << double(1.0*selectedEntries/nentries) * 100 << "% \r";

    psiZDCC = Psi(qyC,qxC);
    psiZDCA = Psi(qyA,qxA);

    selectedEntries++; 

    for (int ishift = 1; ishift <= 10; ishift++) {
        shiftprofileC->Fill(cent, 0.5, ishift - 0.5, std::sin(ishift * 1.0 * psiZDCC));
        shiftprofileC->Fill(cent, 1.5, ishift - 0.5, std::cos(ishift * 1.0 * psiZDCC));
        shiftprofileA->Fill(cent, 0.5, ishift - 0.5, std::sin(ishift * 1.0 * psiZDCA));
        shiftprofileA->Fill(cent, 1.5, ishift - 0.5, std::cos(ishift * 1.0 * psiZDCA));
      }

    }

    TFile* fProfiles = new TFile(Form("ShiftProfiles.root"), "RECREATE");
    shiftprofileC->Write();
    shiftprofileA->Write();
    fProfiles->Close(); 


    std::cout<<"Shift profiles filled"<<std::endl;

    for(Int_t iev=0; iev<nentries; iev++){
   
        tree->GetEntry(iev);  
        // fill calibration thnsparse 
        if(iev==0) it_out = iteration; 
    
        if(!isSelected) continue; 
        if(selectedEntries % 100000 == 0 ) std::cout<<"Processing entry: " << selectedEntries<<"\n";
        selectedEntries++; 

        float coeffshiftxZDCC = 0.0;
        float coeffshiftyZDCC = 0.0;
        float coeffshiftxZDCA = 0.0;
        float coeffshiftyZDCA = 0.0;
  
        double deltaPsiZDCA = 0;
        double deltaPsiZDCC = 0;

        QXA_QXC[0]->Fill(cent, qxA*qxC); 
        QXA_QYC[0]->Fill(cent, qxA*qyC); 
        QYA_QXC[0]->Fill(cent, qyA*qxC); 
        QYA_QYC[0]->Fill(cent, qyA*qyC); 
    
        double psiZDCC = Psi(qyC,qxC);
        double psiZDCA = Psi(qyA,qxA);

        double psiZDCAshift = psiZDCA;
        double psiZDCCshift = psiZDCC;
    
        SPplaneA[0]->Fill(psiZDCA,cent,1);
        SPplaneC[0]->Fill(psiZDCC,cent,1);
        SPplaneAplusC[0]->Fill(0.5*(psiZDCA+psiZDCC),cent,1);
        SPplaneAC[0]->Fill(psiZDCA,psiZDCC,1);
        CosdPhi[0]->Fill(cent,TMath::Cos(psiZDCA - psiZDCC));
        SindPhi[0]->Fill(cent,TMath::Sin(psiZDCA - psiZDCC));

        int nshift = 4; 
        for (int ishift = 1; ishift <= nshift; ishift++) {
            int binshiftxZDCC = shiftprofileC->FindBin(cent, 0.5, ishift - 0.5); // bin 0.5
            int binshiftyZDCC = shiftprofileC->FindBin(cent, 1.5, ishift - 0.5);
            int binshiftxZDCA = shiftprofileA->FindBin(cent, 0.5, ishift - 0.5);
            int binshiftyZDCA = shiftprofileA->FindBin(cent, 1.5, ishift - 0.5);
  
            if (binshiftxZDCC > 0)
              coeffshiftxZDCC = shiftprofileC->GetBinContent(binshiftxZDCC);
            if (binshiftyZDCC > 0)
              coeffshiftyZDCC = shiftprofileC->GetBinContent(binshiftyZDCC);
            if (binshiftxZDCA > 0)
              coeffshiftxZDCA = shiftprofileA->GetBinContent(binshiftxZDCA);
            if (binshiftyZDCA > 0)
              coeffshiftyZDCA = shiftprofileA->GetBinContent(binshiftyZDCA);
          deltaPsiZDCC += ((2 / (1.0 * ishift)) * (-1.0 * coeffshiftxZDCC * std::cos(ishift * 1.0 * psiZDCC) + coeffshiftyZDCC * std::sin(ishift * 1.0 * psiZDCC)));
          deltaPsiZDCA += ((2 / (1.0 * ishift)) * (-1.0 * coeffshiftxZDCA * std::cos(ishift * 1.0 * psiZDCA) + coeffshiftyZDCA * std::sin(ishift * 1.0 * psiZDCA)));
        }
  
        psiZDCCshift += deltaPsiZDCC;
        psiZDCAshift += deltaPsiZDCA;
  
        // Normalize angles to [-pi, pi]
        psiZDCCshift = std::atan2(std::sin(psiZDCCshift), std::cos(psiZDCCshift));
        psiZDCAshift = std::atan2(std::sin(psiZDCAshift), std::cos(psiZDCAshift));

        SPplaneA[1]->Fill(psiZDCAshift,cent,1);
        SPplaneC[1]->Fill(psiZDCCshift,cent,1);


        double qXaShift = std::hypot(qxA, qyA) * std::cos(psiZDCAshift);
        double qYaShift = std::hypot(qxA, qyA) * std::sin(psiZDCAshift);
        double qXcShift = std::hypot(qxC, qyC) * std::cos(psiZDCCshift);
        double qYcShift = std::hypot(qxC, qyC) * std::sin(psiZDCCshift);

  
        QXA_QXC[1]->Fill(cent, qXaShift*qXcShift); 
        QXA_QYC[1]->Fill(cent, qXaShift*qYcShift); 
        QYA_QXC[1]->Fill(cent, qYaShift*qXcShift); 
        QYA_QYC[1]->Fill(cent, qYaShift*qYcShift); 
    
        
        CosdPhi[1]->Fill(cent,TMath::Cos(psiZDCAshift - psiZDCCshift));
        SindPhi[1]->Fill(cent,TMath::Sin(psiZDCAshift - psiZDCCshift)); 


        SPplaneAplusC[1]->Fill(0.5*(psiZDCAshift+psiZDCCshift),cent,1);
        SPplaneAC[1]->Fill(psiZDCAshift,psiZDCCshift,1);
      

    }


    TFile* f = new TFile(Form("outSHIFT%d.root", nshift), "RECREATE");
    for(int i=0; i<2; i++){
        SPplaneA[i]->Write();
        SPplaneC[i]->Write();
        SPplaneAplusC[i]->Write();
        SPplaneAC[i]->Write();
        CosdPhi[i]->Write();
        SindPhi[i]->Write();
        QXA_QXC[i]->Write();
        QXA_QYC[i]->Write();
        QYA_QXC[i]->Write();
        QYA_QYC[i]->Write();
    }
    f->Close();
}