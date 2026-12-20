## general notes for hierarcy and structure

proposed hierarcy based on an "intuitive" understanding of modular synthesis

The programm should have parts which the programmer can identify easily and do mathematical operations clearly where the have effects.

Modules should be split into three categories:

sources: modules concerning data being put into the system like keyboard inputs, time etc

operations: things which operate on data for instance in the sprite module the draw sprite function should be here although the use of the player object should be in the base of the src tree in modules. The src base should include modules which call the sources and the operations modules to "draw" the thing like the sprites. I want operations in a sense to be almost clean maths and functions so tuning them is easy





Proposed scr structure 

Base: player, composition, renderer

    operations: raycaster, sky, sprite, projection, signals
    
    sources: map, mov-params, visual-params
