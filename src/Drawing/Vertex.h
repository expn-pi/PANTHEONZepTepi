#pragma once

#include <vector>

#include <GL/glut.h>

class Vertex
{
    private:
    
        float _coordinates[2];
        
	public:
		
		// Constructors
	
		Vertex()
		{
			for (int i=0; i<2; i++)
			{
				this->_coordinates[i] = 0; 
			}		
		}
	
		Vertex(float x, float y)
		{
			this->_coordinates[0] = x;
			this->_coordinates[1] = y;
		}
	
		Vertex(float coordinates[2])
		{
			for (int i=0; i<2; i++)
			{
				float coordinate = coordinates[i];
				
				this->_coordinates[i] = coordinate; 
			}
		}
	
		Vertex(std::vector<float> vertexCoordinates)
		{
			size_t size = vertexCoordinates.size();
			
			for (size_t i=0; i<size; i++)
			{
				this->_coordinates[i] = vertexCoordinates[i];
			}
		}
		// Local
	
		float GetCoordinate(int index)
		{
			return this->_coordinates[index];
		}
	
		static std::vector<Vertex> GetVertices(
			std::vector<std::vector<float>> verticesCoordinates
		)
		{
			std::vector<Vertex> vertices;
			
			for (
				std::vector<float> vertexCoordinates :
					verticesCoordinates
			)
			{
				Vertex vertex = Vertex(vertexCoordinates);
				
				vertices.push_back(vertex);	
			}
			
			return vertices;
		} 
};