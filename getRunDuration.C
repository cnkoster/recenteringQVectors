
void getRunDuration(std::vector<int> Runs = {544116}) {
    
    auto& cc = o2::ccdb::BasicCCDBManager::instance();


    for(int Run : Runs){
        std::ofstream outfile(Form("run_duration_%i.txt", Run), std::ios::out);
        if (!outfile.is_open()) {
            std::cerr << "Error opening file for writing!" << std::endl;
            return;
        }
        outfile <<"# RUN START END"<< std::endl;
      
        auto duration = cc.getRunDuration(Run);
        outfile << Run << " " <<  duration.first <<" "<< duration.second << std::endl;    
        outfile.close();
    }
    
    std::cout << "Run duration written" << std::endl;
}