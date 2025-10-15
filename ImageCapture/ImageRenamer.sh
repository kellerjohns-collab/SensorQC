#!/bin/bash

#Introductory things
IFS=^

if [ "$#" -ne 2 ] && [ "$#" -ne 3 ]; then
   echo "usage source ImageRenamer.sh dir sensortype (testmode=1)"
   return 1
fi

if [ "$2" != "R0" ] && [ "$2" != "R2" ] && [ "$2" != "R3" ]; then
    echo "Sensor type must be R0, R2, or R3. Exiting."
    return 1
fi

IMGDIR=$1

TESTMODE=1
if [ "$#" == 3 ]; then TESTMODE=$3
fi

#Remove the leading black image
rm $IMGDIR/000_*

#Set the number of x and y steps expected, check that the number of files is correct.
nFiles=0
for file in $IMGDIR/*Cam*; do nFiles=$((nFiles+1)); done

if [ "$2" == "R0" ]; then
    xsteps=13
    ysteps=18
    if [ "$nFiles" != 229 ]; then
	echo "Error: 229 files expected for R0, ${nFiles} observed. Exiting."
	return 1
    fi
fi

if [ "$2" == "R2" ]; then
    xsteps=17
    ysteps=11
    if [ "$nFiles" != 187 ]; then
	echo "Error: 187 files expected for R2, ${nFiles} observed. Exiting."
	return 1
    fi
fi

if [ "$2" == "R3" ]; then
    xsteps=11
    ysteps=20
    if [ "$nFiles" != 208 ]; then
	echo "Error: 208 files expected for R3, ${nFiles} observed. Exiting."
	return 1
    fi
fi

#Wind around the grid renaming the files
xcount=1 
ycount=1 

for file in $IMGDIR/*Cam*; do
    
    if [ $TESTMODE != 0 ]; then
	echo oldname=$file, newname=$IMGDIR/x"$xcount"_y"$ycount".bmp
    else
	mv $file $IMGDIR/x"$xcount"_y"$ycount".bmp
    fi

    if (( $((xcount%2)) == 0 ))
    then
	ycount=$((ycount-1))
    else
	ycount=$((ycount+1))
    fi
    if (( "$ycount" > "$ysteps" ))
    then
	xcount=$((xcount+1))
	ycount=$((ycount-1))
    fi
    if (( "$ycount" == 0 ))
    then
	xcount=$((xcount+1))
	ycount=$((ycount+1))
    fi

done

#Fill out the rectangle with blank jpgs as needed
if [ "$2" == "R0" ]; then
    if [ $TESTMODE != 0 ]; then
	echo cp blank.jpg $IMGDIR/x13_y14.bmp
	echo cp blank.jpg $IMGDIR/x13_y15.bmp
	echo cp blank.jpg $IMGDIR/x13_y16.bmp
	echo cp blank.jpg $IMGDIR/x13_y17.bmp
	echo cp blank.jpg $IMGDIR/x13_y18.bmp
    else
	cp blank.jpg $IMGDIR/x13_y14.bmp
	cp blank.jpg $IMGDIR/x13_y15.bmp
	cp blank.jpg $IMGDIR/x13_y16.bmp
	cp blank.jpg $IMGDIR/x13_y17.bmp
	cp blank.jpg $IMGDIR/x13_y18.bmp
    fi
fi

if [ "$2" == "R3" ]; then
    if [ $TESTMODE != 0 ]; then
	echo cp blank.jpg $IMGDIR/x11_y9.bmp
	echo cp blank.jpg $IMGDIR/x11_y10.bmp
	echo cp blank.jpg $IMGDIR/x11_y11.bmp
	echo cp blank.jpg $IMGDIR/x11_y12.bmp
	echo cp blank.jpg $IMGDIR/x11_y13.bmp
	echo cp blank.jpg $IMGDIR/x11_y14.bmp
	echo cp blank.jpg $IMGDIR/x11_y15.bmp
	echo cp blank.jpg $IMGDIR/x11_y16.bmp
	echo cp blank.jpg $IMGDIR/x11_y17.bmp
	echo cp blank.jpg $IMGDIR/x11_y18.bmp
	echo cp blank.jpg $IMGDIR/x11_y19.bmp
	echo cp blank.jpg $IMGDIR/x11_y20.bmp
    else
	cp blank.jpg $IMGDIR/x11_y9.bmp
	cp blank.jpg $IMGDIR/x11_y10.bmp
	cp blank.jpg $IMGDIR/x11_y11.bmp
	cp blank.jpg $IMGDIR/x11_y12.bmp
	cp blank.jpg $IMGDIR/x11_y13.bmp
	cp blank.jpg $IMGDIR/x11_y14.bmp
	cp blank.jpg $IMGDIR/x11_y15.bmp
	cp blank.jpg $IMGDIR/x11_y16.bmp
	cp blank.jpg $IMGDIR/x11_y17.bmp
	cp blank.jpg $IMGDIR/x11_y18.bmp
	cp blank.jpg $IMGDIR/x11_y19.bmp
	cp blank.jpg $IMGDIR/x11_y20.bmp
    fi
fi

