using System;
using System.Collections.Generic;
using System.Text;

namespace DFS
{
    public class PathFinder
    {
        public Dictionary<int, Dictionary<int, int>> RemoveFromMatrix(Dictionary<int, Dictionary<int, int>> matrix, int node)
        {
            Dictionary<int, Dictionary<int, int>> newMatrix = new();
            foreach (int key in matrix.Keys)
            {
                if (key != node)
                {
                    newMatrix[key] = new(matrix[key]);
                    newMatrix[key].Remove(node);
                }
            }

            return newMatrix;
        }

        public (List<int>, int) FindPath(Dictionary<int, Dictionary<int, int>> matrix, int currentNode, int goal, int bound = int.MaxValue)
        {
            if (matrix.Count == 0)
            {
                return ([], 0);
            }
            if (currentNode == goal)
            {
                return ([goal], 0);
            }

            List<int> connectedNodes = new();
            foreach (int key in matrix.Keys)
            {
                foreach (int node in matrix[key].Keys)
                {
                    if (node == currentNode)
                    {
                        connectedNodes.Add(key);
                    }
                }
            }
            foreach (int node in matrix[currentNode].Keys)
            {
                connectedNodes.Add(node);
            }

            List<int> route = new();
            int routeLength = bound;

            Dictionary<int, Dictionary<int, int>> reducedMatrix = RemoveFromMatrix(matrix, currentNode);
            foreach (int node in connectedNodes)
            {
                int distance;
                if (node < currentNode)
                {
                    distance = matrix[node][currentNode];
                }
                else
                {
                    distance = matrix[currentNode][node];
                }
                if (distance < routeLength)
                {
                    (List<int> foundRoute, int foundLength) = FindPath(reducedMatrix, node, goal, routeLength - distance);
                    foundLength += distance;
                    if (foundLength < routeLength && foundLength >= 0)
                    {
                        route = foundRoute;
                        routeLength = foundLength;
                    }
                }
            }

            route.Add(currentNode);

            return (route, routeLength);
        }
    }
}
