# OpenGL - Digital Cluster
This is a personal side-project: a **Digital Cluster** developed using **C++** and **OpenGL**, inspired by the **SEAT Leon dashboard design**.  
It is for **educational and learning purposes only**. This is **not a commercial project**, and all design elements have been **modified and adapted**; it is **not a direct copy**.

## Screenshot
The following screenshot shows the application during runtime:
![Digital Cluster](res/images/digital_cluster_img.png)



## Key Points

- Developed without Qt or other frameworks to understand the **underlying logic**.  
- Learned the basics of **OpenGL**, including **Vertex**, **Shader**, and **Texture** structures.  
- The project focuses on learning core concepts for **potential future commercial projects**.

## License

**All Rights Reserved** – the code and assets in this repository are the property of the author and may not be used or distributed without explicit permission.

> Note: This project is **inspired by the design language of the SEAT Leon**.  
> It is a personal, educational project and is **not connected to SEAT in any way**.



# Building the Project

The project is managed by the CMake Build tool.
Creating and switching to the target build directory.
```bash
$ mkdir build
$ cd build
```
Running the cmake commands.

```bash
$ cmake ..
$ cmake --build .
```

# Runing the Project
The build process will create a bin directory on the root of the project.
And inside a binary executable will be generated named digital_cluster

```bash
$ cd ../bin
$ ./digital_cluster
```
