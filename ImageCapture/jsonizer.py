import argparse
import subprocess
import os

def jsonizer(directory: str = 'W000',
             shape: str = '0'):

    #Get the date and time
    dastr = subprocess.run(["ls","--full-time",directory+"/x1_y1.bmp"],capture_output=True)
    masterstr = str(dastr.stdout)
    #print(masterstr)
    date = masterstr[36:56]
    tdate = date.replace(" ","T")
    
    #Get the wafer number
    myW = directory.find('/W')
    wafer = directory[myW+2:len(directory)]
    if len(wafer) == 3: wafer = '0'+wafer
    
    #Get the scan scheme
    scheme = 'R3_Carleton_11cols_20rows_v01' 
    if shape == '0': scheme = 'R0_Carleton_13cols_18rows_v01'
    if shape == '2': scheme = 'R2_Carleton_17cols_11rows_v01'

    #Get the file name
    myV = directory.find('VP')
    jname = directory[myV:myV+8]+"_"+wafer+".json"
        
    with open(jname, "w") as ff: 
        print('{', file=ff)
        print('    "component": "20USES{}000{}",'.format(shape,wafer), file=ff)
        print('    "date": "{}000Z",'.format(tdate), file=ff)
        print('    "scan_scheme": "{}",'.format(scheme), file=ff)
        print('    "comments": "",', file=ff)
        print('    "instrument" : "CA-H2100M",', file=ff)
        print('    "institution": "CU",', file=ff)
        print('    "run_number": "0",', file=ff)
        print('    "thumbnail_comment": "",', file=ff)
        print('    "fullRes_comment": "",', file=ff)
        print('    "images_directory": "{}",'.format(directory), file=ff)
        print('    "images_paths_file": "",', file=ff)
        print('    "extra_files_paths_file": ""', file=ff)
        print('}', file=ff)

    return

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument('-d','--dir', dest='directory',  help = 'directory')
    parser.add_argument('-r','--shape', dest='shape',  help = '0, 2, 3')

    args = parser.parse_args()

    basedir = '/eos/user/j/jkeller/ImageCapture/'
    #basedir = '/home/john/atlas/Sensors/imagetester/'

    dir2 =  os.fsencode(basedir+args.directory)
    for subdir in os.listdir(dir2):

        dirname = basedir+args.directory+"/"+os.fsdecode(subdir)
        #print("dirname = "+dirname)
        jsonizer(dirname, args.shape)
