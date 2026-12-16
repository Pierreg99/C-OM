#define CL_TARGET_OPENCL_VERSION 120
#include <CL/cl.h>
#include <stdio.h>
#include <stdlib.h>
#define REQUIRE(expr) do { if(!(expr)) { fprintf(stderr,"OpenCL check failed at line %d (status %d)\n",__LINE__,err); goto done; } } while(0)
int main(int argc,char **argv) {
    int result=1; cl_int err=CL_SUCCESS; cl_uint np=0;
    cl_platform_id platforms[16]; cl_device_id device=NULL;
    cl_context context=NULL; cl_command_queue queue=NULL;
    cl_program program=NULL; cl_kernel kernel=NULL;
    cl_mem a=NULL,b=NULL,out=NULL;
    FILE *file=NULL; char source[8193]; size_t length=0;
    float x[5]={1,2,3,4,5},y[5]={41,40,39,38,37},z[5]={0};
    const cl_uint n=5; const size_t global=8;
    REQUIRE(argc==2);
    file=fopen(argv[1],"rb"); REQUIRE(file);
    length=fread(source,1,sizeof source,file);
    REQUIRE(!ferror(file) && length>0 && length<sizeof source);
    REQUIRE(clGetPlatformIDs(16,platforms,&np)==CL_SUCCESS && np>0 && np<=16);
    for(cl_uint i=0;i<np && !device;++i) {
        cl_device_id candidate=NULL;
        if(clGetDeviceIDs(platforms[i],CL_DEVICE_TYPE_CPU,1,&candidate,NULL)==CL_SUCCESS) device=candidate;
    }
    REQUIRE(device);
    char name[256]={0};
    REQUIRE(clGetDeviceInfo(device,CL_DEVICE_NAME,sizeof name,name,NULL)==CL_SUCCESS);
    context=clCreateContext(NULL,1,&device,NULL,NULL,&err); REQUIRE(context && err==CL_SUCCESS);
    queue=clCreateCommandQueue(context,device,0,&err); REQUIRE(queue && err==CL_SUCCESS);
    const char *src=source;
    program=clCreateProgramWithSource(context,1,&src,&length,&err); REQUIRE(program && err==CL_SUCCESS);
    err=clBuildProgram(program,1,&device,NULL,NULL,NULL);
    if(err!=CL_SUCCESS) {
        char log[4096]={0}; clGetProgramBuildInfo(program,device,CL_PROGRAM_BUILD_LOG,sizeof log,log,NULL);
        fprintf(stderr,"%s\n",log);
    }
    REQUIRE(err==CL_SUCCESS);
    kernel=clCreateKernel(program,"add",&err); REQUIRE(kernel && err==CL_SUCCESS);
    a=clCreateBuffer(context,CL_MEM_READ_ONLY|CL_MEM_COPY_HOST_PTR,sizeof x,x,&err); REQUIRE(a && err==CL_SUCCESS);
    b=clCreateBuffer(context,CL_MEM_READ_ONLY|CL_MEM_COPY_HOST_PTR,sizeof y,y,&err); REQUIRE(b && err==CL_SUCCESS);
    out=clCreateBuffer(context,CL_MEM_WRITE_ONLY,sizeof z,NULL,&err); REQUIRE(out && err==CL_SUCCESS);
    REQUIRE(clSetKernelArg(kernel,0,sizeof a,&a)==CL_SUCCESS);
    REQUIRE(clSetKernelArg(kernel,1,sizeof b,&b)==CL_SUCCESS);
    REQUIRE(clSetKernelArg(kernel,2,sizeof out,&out)==CL_SUCCESS);
    REQUIRE(clSetKernelArg(kernel,3,sizeof n,&n)==CL_SUCCESS);
    REQUIRE(clEnqueueNDRangeKernel(queue,kernel,1,NULL,&global,NULL,0,NULL,NULL)==CL_SUCCESS);
    REQUIRE(clEnqueueReadBuffer(queue,out,CL_TRUE,0,sizeof z,z,0,NULL,NULL)==CL_SUCCESS);
    for(cl_uint i=0;i<n;++i) REQUIRE(z[i]==42.0f);
    printf("OpenCL CPU device: %s; 5/5 values equal 42\n",name); result=0;
done:
    if(out) clReleaseMemObject(out);
    if(b) clReleaseMemObject(b);
    if(a) clReleaseMemObject(a);
    if(kernel) clReleaseKernel(kernel);
    if(program) clReleaseProgram(program);
    if(queue) clReleaseCommandQueue(queue);
    if(context) clReleaseContext(context);
    if(file) fclose(file);
    return result;
}
