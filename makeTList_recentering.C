   void makeTList(int runnumber, const char* period){

    TList* outist = new TList(); 

    const char* outfilename = Form("LHC23/OutCorrections_%i.root", runnumber); 
    const char* checkfilename = outfilename; 

    TFile* checkFile = TFile::Open(checkfilename, "READ");
    if (checkFile && !checkFile->IsZombie()) {
      std::cout << "File " << checkfilename << " already exists. Skipping." << std::endl;
      checkFile->Close();
      delete checkFile;
      return;  
    } else { std::cout << "File " << checkfilename << " does not exist yet!! " << std::endl;}

    bool allPresent = true; 

    for(int iteration = 1; iteration < 6; iteration++){
      for(int step = 1; step<6; step++){ 
        const char* fileName = Form("LHC23%s/%i/Calibration_constants_it%i_step%i.root", period, runnumber, iteration, step);
        TFile* file = TFile::Open(fileName); 
        if(!file) {
          std::cout<< fileName << " not found... we continue with the next run without creating CCDB object! \n"; 
          allPresent = false; 
          return;
        }
        TList* subList = (TList*)file->Get("ccdb_object"); 
        subList->SetName(Form("it%i_step%i", iteration, step));

        outist->Add(subList); 
      }
    }

    TFile* outfile = TFile::Open(outfilename, "RECREATE"); 

     outist->Write("ccdb_object",1); 
     outfile->Close(); 
  }