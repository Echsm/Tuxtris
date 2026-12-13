window 0 0 should use glfwGetMonitorWorkarea();



Performance
    Generating Coordinates could be done on the GPU
    => Squares: Memocopy the grid and change the relevant squares instead of full copy
    => Shader should be reusiable gridRenderer using uinforms (int sizex int sizey) (int initialposx int initialposy) to figure out the coordiantes;
    drawArrays() can be called 3 times on the same data with different offsets and uniforms (offset has to be parsed as uniform);
 


Feat:
    parse a Proper AnimationTime value with each square;
    Shader Background mode (shader driven) (Fancy shaders)

