#include <cstdio>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>

//Script to turn csv files into the base of a .dat file for upload to the database
//You can get the csv file from the google spreadsheet by File->Download->Comma separated values (.csv)
//The resulting .csv file should be the input to the function

//You also need a file which lists the dates, taken from the metrology output. Its location is hard-coded below.
//See the comment on Converter.C
//Note the year is hard-coded at the top. You should change that as needed.

//For each sensor with comments, you also need to input *by hand* the damage location, damage type, and link to the image.
//This script is not smart enough to figure that out for you.
//The script also assumes the only comments are in the edge scan, corners, or general comments fields. Any others need to be entered by hand.

//Only does one directory at a time. So if a delivery has (say) R0 and R2, you need to do them separately and concatenate.

//All of the output should be checked to make sure it's right. This may not always work.

void datmaker(string input){

  TString Months[12] = {"Jan ","Feb ","Mar ","Apr ","May ","Jun ","Jul ","Aug ","Sep ","Oct ","Nov ","Dec "};
  TString year = "2023";
  TString filelist = "../Metrology/FileList.txt";
  
  TString shape = "R0";
  if(input.find("R3") != string::npos) shape = "R3";
  if(input.find("R2") != string::npos) shape = "R2";


  //Top matter
  cout<<"Institute: CU"<<endl;
  cout<<"RunNumber: 1"<<endl;
  cout<<"#BatchWaferNo; SN; Date; Time; Result; Comments; ScratchPadImage; Location1; DamageType1; Images1; Location2; DamageType2; Images2; Location3; DamageType3; Images3; Location4; DamageType4; Images4; Location5; DamageType5; Images5; Location6; DamageType6; Images6 # 1st line with keywords"<<endl;
  cout<<"#"<<endl;
  cout<<"#================================"<<endl;
  cout<<"#ATLAS18 "+shape<<endl;
  cout<<"#================================"<<endl;
  
  istream* ifs1 = new ifstream(input);
  string str;

  while (getline(*ifs1,str)){
    
    if(str.find("VP") == string::npos) continue;

    //separate by commas
    vector<TString>* svec = new vector<TString>();
    size_t com0 = 0;
    size_t com1 = 0;

    //cout<<str<<endl;
    
    while(1){
      com1 = str.find(",",com0);
      if(com1 == string::npos) break;
      string sub = str.substr(com0,com1-com0);
      if(sub.find("\"") != string::npos){
	com1 = str.find(",",com1+1);
	sub = str.substr(com0+1,com1-(com0+2));
      }
      
      svec->push_back((TString)sub);
      com0 = com1+1;
    }

    //For testing:
    // for(int i = 0; i < svec->size();i++){
    //   cout<<svec->at(i)<<" ";
    // }
    // cout<<endl;

    //Wafer number
    cout<<svec->at(0)<<"-"<<svec->at(1)<<"; ";

    //Serial number
    TString wstr = "";
    if(svec->at(1).Length() == 4) wstr = "00"+(svec->at(1))(1,3);
    if(svec->at(1).Length() == 5) wstr = "0"+(svec->at(1))(1,4);
    cout<<"20USES"<<shape[1]<<"00"<<wstr<<"; ";

    //Date (taken from metrology file)
    TString month = "";
    TString day = "";
    istream* ifs2 = new ifstream(filelist);
    string str2;
    
    while (getline(*ifs2,str2)){
      if(str2.find(svec->at(0)) == string::npos || str2.find(svec->at(1)) == string::npos) continue;
      size_t mbeg = 0;
      for(int i = 0; i <12; i++){
	if(str2.find(Months[i]) != string::npos ){ mbeg = str2.find(Months[i]); break; }
      }
      month = str2.substr(mbeg,3);
      day = str2.substr(mbeg+4,2);
      break;
    }
    
    TString day0(day);
    day0.ReplaceAll(" ","0");
    cout<<day0<<" "<<month<<" "<<year<<"; ; ";
    
    //Pass or fail?
    TString pass = "Pass";
    if(svec->at(10).Contains("No") || svec->at(10).Contains("no")) pass = "Fail";
    cout<<pass<<"; ";


    //Comments
    TString comments = "";
    if(svec->at(8) != "ok") comments = svec->at(8);
    if(svec->at(9) != "ok"){
      if(comments == "") comments = svec->at(9);
      else comments = comments+", "+svec->at(9);
    }
    if(svec->at(11) != ""){
      if(comments == "") comments = svec->at(11);
      else comments = comments+", "+svec->at(11);
    }
    if(comments != "") cout<<comments<<"; ; ";

    
    cout<<endl;
  }
  
}
