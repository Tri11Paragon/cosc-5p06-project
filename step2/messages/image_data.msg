packet ClientImageData
{
    unsigned int width;
    unsigned int height;
    double data[];
}

packet ClientImages
{
    ClientImageData images;
}
