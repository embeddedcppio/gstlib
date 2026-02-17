#include <iostream>
#include <eGstElement.h>
using namespace std;

int main( int argc, char * argv[] )
{
    string path="/home/ravi/Downloads/file_example_MP4_480_1_5MG.mp4";
    GstItem<GST_ITEM_FILESRC_ELEMENT_TYPE> fileElement;
    gst_init( &argc, &argv );

    fileElement.create( "LocalSrc", path );   
    
    cout<<"I am here 1"<<endl;

}
