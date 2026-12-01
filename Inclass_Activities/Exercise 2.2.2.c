__global__
void blurKernel(unsigned short int * in, unsigned short int * out, int w, int h)
{
     int Col = blockIdx.x * blockDim.x + threadIdx.x;
     int Row = blockIdx.y * blockDim.y + threadIdx.y;

     // check the boundary condition of the pixel
     if (Col < w && Row < h) {
         // the center pixel
         int pixVal = in[Row * w + Col];
         int pixels = 1;

         // the north pixel
         if(0 <= (Row-1)){
              pixVal += in[(Row-1) * w + Col];
              pixels++;
         }

         // the south pixel
         if(h > (Row+1)){
              pixVal += in[(Row+1) * w + Col];
              pixels++;
         }

         // the west pixel
         if(0 <= (Col-1)){
              pixVal += in[Row * w + (Col-1)];
              pixels++;
         }

         // the east pixel
         if(w > (Col+1)){
              pixVal += in[Row * w + (Col+1)];
              pixels++;
         }

         // Compute the average intensity in the blur window
         out[Row * w + Col] = (unsigned short int)(pixVal / pixels);
     }
}