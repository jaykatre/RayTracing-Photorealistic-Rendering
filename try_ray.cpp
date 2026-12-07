#include "color_custom_library.h"
#include "ray_custom_library.h"
#include "vector_custom_library.h"
#include "hittable_list_custom_library.h"
#include "hittable_custom_library.h"
#include "sphere_custom_library.h"
#include "camera_custom_library.h"
#include "material_custom_library.h"
#include <iostream>
#include <fstream>
#include <atomic>
#include <vector>
#include <thread>
#include <chrono>
#include<sstream>


hittable *scene(){
const int grid_min=-5, grid_max=5;                          // small spheres on a 10x10 grid
const int grid_count=(grid_max-grid_min)*(grid_max-grid_min);
const int num=1+grid_count+3;                                // ground + grid + 3 large spheres
hittable **list=new hittable*[num];
list[0] = new object_as_sphere(vector3(0,-1000,0),1000,new lambertian(vector3(0.5,0.5,0.5)));
	int i = 1;
	for(int a=grid_min;a<grid_max;a++) {
		for(int b=grid_min;b<grid_max;b++) {
			double choose_mat = random_double();
			vector3 center(a+0.9*random_double(),0.2,b+0.9*random_double());
			if(choose_mat < 0.8) {
				list[i++] = new object_as_sphere(center, 0.2, new lambertian(vector3(random_double()*random_double(),random_double()*random_double(),random_double()*random_double())));
			} else if(choose_mat < 0.95) {
				list[i++] = new object_as_sphere(center, 0.2, new metal(vector3(0.5*(1+random_double()),0.5*(1+random_double()),0.5*(1+random_double())),0.5*random_double()));
			} else {
				list[i++] = new object_as_sphere(center, 0.2, new dielectric(1.5));
			}
			
		}
	}
	list[i++] = new object_as_sphere(vector3(0,1,0), 1, new dielectric(1.5));
	list[i++] = new object_as_sphere(vector3(-4,1,0), 1, new lambertian(vector3(.4,.2,.1)));
	list[i++] = new object_as_sphere(vector3(4,1,0), 1, new metal(vector3(.7,.6,.5),0));
	return new hittable_list(list,i);
//return new hittable_list(list,num);
}

hittable *world=scene();
int sample_pixel=100;
int image_width=400;
int image_height=200;
double dist_to_focus = 10.0;
double aperture = 0.1;
vector3 lookfrom(13,3,2);
vector3 lookat(0,0,0);
camera cam(lookfrom,lookat,vector3(0,1,0),20, double(image_width)/double(image_height),aperture,dist_to_focus);
//cam.render(world,image_width,image_height,sample_pixel);
    

// static void fast_trace(int i ,int j)
// {
//     //std::cout<< "P3\n" << image_width << " " << image_height << "\n255\n";
//             vector3 col(0,0,0);
//             for(int k=0;k<sample_pixel;k++)
//             {
//             double delta_u=double(i+random_double())/image_width;
//             double delta_v=double(j+random_double())/image_height;
//             ray temp=cam.get_ray(delta_u,delta_v);
//             //vector3 point=temp.at(2.0);
//             col+=cam.ray_color(temp,world,0);
//             }
//             col/=double(sample_pixel);
//             //do_color(std::cout,col);
//             col = vector3(sqrt(col.r()),sqrt(col.g()),sqrt(col.b()));
// 			int ir = int(255.99*col[0]);
// 			int ig = int(255.99*col[1]);
// 			int ib = int(255.99*col[2]);
// 			//if(x % image_width == 1) sdltemplate::loop(); 
// 			std::cout << ir << " " << ig << " " << ib << "\n";
        
// }

// Renders scanline j (j=0 is the bottom of the image) into `out`, one RGB triple per pixel.
void render_row(int j, int* out) {
	for (int i = 0; i < image_width; ++i) {
		vector3 col(0,0,0);
		for (int sample = 0; sample < sample_pixel; ++sample) {
			double delta_u=double(i+random_double())/image_width;
			double delta_v=double(j+random_double())/image_height;
			ray r = cam.get_ray(delta_u, delta_v);
			col += cam.ray_color(r,world,0);
		}
		col/=double(sample_pixel);
		col= vector3(sqrt(col.r()),sqrt(col.g()),sqrt(col.b()));   // gamma 2
		out[3*i+0] = int(255.99*col[0]);
		out[3*i+1] = int(255.99*col[1]);
		out[3*i+2] = int(255.99*col[2]);
	}
}

int main() {
	auto start = std::chrono::high_resolution_clock::now();
	const char* output_file = "output_final_12.ppm";

	std::ofstream image(output_file);
	if (!image) {
		std::cerr << "Error: Could not open the file for writing." << std::endl;
		return 1;
	}

	// Pixels stored top row first (PPM order), so no flip is needed afterwards.
	std::vector<int> pixels(3 * image_width * image_height);

	// Thread pool: a fixed number of workers pull whole rows from a shared counter.
	// Rows near the horizon cost more than sky rows, so dynamic hand-out balances the load.
	unsigned num_threads = std::thread::hardware_concurrency();
	if (num_threads == 0) num_threads = 4;
	std::atomic<int> next_row{0};
	std::atomic<int> rows_done{0};

	std::vector<std::thread> workers;
	workers.reserve(num_threads);
	for (unsigned t = 0; t < num_threads; ++t) {
		workers.emplace_back([&]() {
			int row;
			while ((row = next_row.fetch_add(1)) < image_height) {
				int j = image_height - 1 - row;      // row 0 of the file is the top scanline
				render_row(j, &pixels[3 * row * image_width]);
				rows_done.fetch_add(1);
			}
		});
	}

	// Progress report from the main thread while the workers render.
	while (rows_done.load() < image_height) {
		std::clog << "\rScanlines remaining: " << (image_height - rows_done.load()) << "   " << std::flush;
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
	}
	for (auto& w : workers) w.join();

	image << "P3\n" << image_width << " " << image_height << "\n255\n";
	for (size_t p = 0; p < pixels.size(); p += 3) {
		image << pixels[p] << ' ' << pixels[p+1] << ' ' << pixels[p+2] << '\n';
	}
	image.close();

	std::clog << "\rDone.                         \n";
	auto end = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> elapsed = end - start;
	std::cout << "Image generated successfully in " << output_file << " using "
	          << num_threads << " threads\n";
	std::cout << "Time taken to render the image: " << elapsed.count() << " seconds\n";
}
