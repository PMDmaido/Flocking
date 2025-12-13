# Flocking (Agent Simulation in Unreal Engine C++)

This project is an implementation of the **Boids flocking algorithm** written entirely in **C++ using Unreal Engine**.  
The goal of the project is to explore emergent group behavior using simple, local agent rules.

A gameplay video of the simulation can be found here:  
**Gameplay Video:** https://drive.google.com/file/d/1c8L6ad_wwzEwvIny3DJZSwXbgZTCgswo/view?usp=drive_link 

---

## Overview

The simulation consists of multiple autonomous agents (“boids”) that move through space and interact only with nearby neighbors.  
Each agent follows a small set of simple rules, yet complex flocking behavior emerges at runtime.

The project was implemented using:
- Unreal Engine 5
- C++
- Custom GameMode, Manager, and Agent classes
- No physics-based flocking or Blueprint logic for behavior

---

## Boids Rules Implemented

Each agent updates its velocity every frame based on the following rules:

### 1. Cohesion
Agents steer toward the **average position** of nearby agents.

### 2. Separation
Agents steer toward the **average position** of nearby agents.

### 3. Alignment
Agents attempt to match the average velocity of nearby agents.
This produces smooth, coordinated movement and directional agreement.

## Additional Tweaks

### 4. Bounding Rule
A soft boundary keeps agents within a visible box.
Instead of hard collisions, agents are gently pushed back toward the center when they exit the bounds.

### 5. Swirling Wind Field
A rotating wind force is applied, causing agents to circulate inside the bounding volume.
A vertical sinusoidal component was added, creating a helical flow that moves agents up and down over time.




