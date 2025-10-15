#include <cstdio>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>

// Function to convert the csv output files from metrology into database .dat format.
// Author: John Keller
// Version 2.3 (November 2023)

// Your directory *must* contain a file called FileList.txt which is the output of ls -lt for the csv file(s) you want to run over.
// You may get this file by doing something like ls -lt path/*csv > FileList.txt.
// This is necessary in order to correctly get the date and time when the file was produced.
// You also need the file R0xy.txt (or likewise for other sensors) which has the x and y coordinates of the output grid.

// The temperature and humidity may be passed as input parameters or be entered at runtime.
// The fourth input parameter indicates whether to give the bow or thickness output. Generally, you need both for each sensor, so run this script twice.
// The run number may be passed as a paramater or will be assumed to be 1.
// You may enter any comments you have during running.
// Note that the year is hardcoded and should be changed as needed.

// The following line can be used from the command line to put everything into a .dat file for the bow, with no comments:
// yes "" | root -l -b -q Converter.C\(\"R0_prepro/VPX32468-W031.csv\"\,\"22\",\"45\"\) | tail -n +4 > R0_prepro/VPX32468-W00031_Bow_001.dat
// Likewise for the thickness you could do:
// yes "" | root -l -b -q Converter.C\(\"R0_prepro/VPX32468-W031.csv\"\,\"22\",\"45\"\,true\) | tail -n +4 > R0_prepro/VPX32468-W00031_Thickness_001.dat

// The bow values are not by default output. There are some lines below you can uncomment to have them printed.
// "Full bow" is max - min across the full sensor image, while "Bow" is max - min across the grid of points.
// Thickness and full thickness are likewise the min.

void Converter(string input, string Temp = "", string Hum = "", bool thick=false, int RunNumber = 1,){

  TString Months[12] = {"Jan ","Feb ","Mar ","Apr ","May ","Jun ","Jul ","Aug ","Sep ","Oct ","Nov ","Dec "};
  TString year = "2023";
  
  // What is the sensor type?
  TString SensorType = "ATLAS17LS";
  if(input.find("R0") != string::npos) SensorType = "ATLAS18R0";
  if(input.find("R2") != string::npos) SensorType = "ATLAS18R2";
  if(input.find("R3") != string::npos) SensorType = "ATLAS18R3";
  
  //Assume the file name is of the form VPX11111-W222.csv
  TString VP = "VPX";
  size_t vpx = input.find("VPX");
  if( vpx == string::npos ){
    vpx = input.find("VPA");
    VP = "VPA";
  }
  TString batch = input.substr(vpx+3,5);
  size_t Wstart = input.find("-W")+2;
  size_t Wend = input.find(".csv");
  int wafersize = Wend-Wstart;
  TString wafer = input.substr(Wstart,wafersize); 

  //Get the date and time from the list of files
  string month, day, hour;
  istream* ifs2 = new ifstream("FileList.txt"); 
  string str;

  while (getline(*ifs2,str)){
    if(str.find(input) != string::npos){
      size_t mbeg = 0;
      for(int i = 0; i <12; i++){
        if(str.find(Months[i]) != string::npos ){ mbeg = str.find(Months[i]); break; }
      }
      //mbeg = 29;//jk
      month = str.substr(mbeg,3);
      day = str.substr(mbeg+4,2);
      hour = str.substr(mbeg+7,5);
    }
  }

  TString day0(day);
  day0.ReplaceAll(" ","0");

  TString leadzeros = "00";
  if(wafersize == 4) leadzeros = "0";
  
  //Extract the sensor ID
  //The first 00 will always stay
  //The lead zeros are part of the increment of the wafer numbers
  TString Snum = "SBSL"; //long strip
  if(SensorType.Contains("SS")) Snum = "SBSS";
  if(SensorType.Contains("R0")) Snum = "SES0";
  if(SensorType.Contains("R1")) Snum = "SES1";
  if(SensorType.Contains("R2")) Snum = "SES2";
  if(SensorType.Contains("R3")) Snum = "SES3";
  if(SensorType.Contains("R4")) Snum = "SES4";
  if(SensorType.Contains("R5")) Snum = "SES5";
  if(Snum == ""){ cout<<"ERROR could not determine sensor type"<<endl; return;}
  TString ID = (TString)"20U"+Snum+"00"+leadzeros+wafer;

  if(Temp == ""){ cout<<"Please enter temperature"<<endl; cin>>Temp;}
  if(Hum == ""){ cout<<"Please enter humidity"<<endl; cin>>Hum;}

  string comments;
  cout<<"Please enter any comments"<<endl;
  getline(cin, comments);
  
  //
  //Header material
  cout<<"Type: "<<SensorType<<endl;
  cout<<"Batch: "<<VP+batch<<endl;
  cout<<"Wafer: "<<leadzeros<<wafer<<endl;
  cout<<"Component: "<<ID<<endl;
  cout<<"Date: "<<day0<<" "<<month<<" "<<year<<endl;
  cout<<"Time: "<<hour<<":00"<<endl;
  cout<<"Institute: CU"<<endl;
  if(!thick) cout<<"TestType: ATLAS18_SHAPE_METROLOGY_V1"<<endl;
  else cout<<"TestType: ATLAS18_MAIN_THICKNESS_V1"<<endl;
  cout<<"CMM: Keyence VR5000 measuring microscope"<<endl;
  if(!thick) cout<<"Probe: Optical"<<endl; 
  cout<<"RunNumber: "<<RunNumber<<endl;
  cout<<"Temperature: "<<Temp<<endl;
  cout<<"Humidity: "<<Hum<<endl;
  cout<<"Comments: "<<comments<<endl;
  

  //
  //Loop through file to get things we want
  
  ifstream ifs0(input.c_str());
  
  TString Bow = "";
  TString Thickness = "";

  vector<TString>* heights = new vector<TString>();
  
  while (getline(ifs0,str)){

    vector<TString>* tempvec = new vector<TString>();
    size_t s1 = 0;
    size_t s2 = 0;
    while (s1 != string::npos){
      s1 = str.find_first_of(",",s2);
      s2 = str.find_first_of(",",s1+1);
      TString tmp = str.substr(s1+2,s2-s1-3);
      tempvec->push_back(tmp);
    }
        
    if(str.find("Min. height") != string::npos) Thickness = tempvec->at(5);
    if(str.find("Max.-Min.") != string::npos) Bow = tempvec->at(5);

    if(str.find("Plane(Point height)") != string::npos) heights->push_back( tempvec->at(5) );
    
  }

  if(Thickness == "") {cout<<"ERROR NO THICKNESS VALUE"<<endl; return;}
  if(Bow == "") {cout<<"ERROR NO BOW VALUE"<<endl; return;}

  float max = 0.;
  float min = 10000.;
  for(unsigned int i = 0; i < heights->size(); i++){
    if( heights->at(i).Atof() > max) max = heights->at(i).Atof();
    if( heights->at(i).Atof() < min) min = heights->at(i).Atof();
  }

  //Uncomment here to get derived parameters
  // cout<<"max = "<<max<<" min = "<<min<<endl;
  //cout<<"Bow (mm) = "<<max-min<<endl;
  // cout<<"Thickness (mm) = "<<min<<endl;

  // cout<<"Full bow (mm): "<<Bow<<endl;
  //cout<<"Full thickness (mm): "<<Thickness<<endl;

  if(thick){
    float AvThick = 1000.*Thickness.Atof();
    cout<<"AvThickness: "<<(int)AvThick<<".0"<<endl;
    return;
  }
  
  cout<<"X[mm]\tY[mm]\tZ[mm]\tZ_bow[mm]"<<endl; 

  vector<TString>* xvals = new vector<TString>();
  vector<TString>* yvals = new vector<TString>();

  ifstream* ifs1;
  if(SensorType.Contains("SS") || SensorType.Contains("LS"))  ifs1 = new ifstream("Barrelxy.txt"); 
  if(SensorType.Contains("R0")) ifs1 = new ifstream("R0xy.txt");
  if(SensorType.Contains("R1")) ifs1 = new ifstream("R1xy.txt");
  if(SensorType.Contains("R2")) ifs1 = new ifstream("R2xy.txt");
  if(SensorType.Contains("R3")) ifs1 = new ifstream("R3xy.txt");
  if(SensorType.Contains("R4")) ifs1 = new ifstream("R4xy.txt");
  if(SensorType.Contains("R5")) ifs1 = new ifstream("R5xy.txt");
  
  while (getline(*ifs1,str)){
    xvals->push_back(str.substr(0,7));
    yvals->push_back(str.substr(8,7));
  }

  
  for(unsigned int i = 0; i < heights->size(); i++){
    cout<<xvals->at(i)<<"\t"<<yvals->at(i)<<"\t"<<heights->at(i)<<"\t"<<heights->at(i)<<endl; 
  }

  
}
