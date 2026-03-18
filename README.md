# Smart Builder - Construction Cost Estimation System

## 📋 Project Overview

**Smart Builder** is a professional C++ application designed to estimate construction costs and manage residential and commercial building projects. The system provides accurate cost calculations, material estimation, project timelines, and comprehensive project management features for contractors and clients.

### Key Features

- **Project Type Support**: Houses and Commercial Buildings
- **Multiple Room Types**: Living Room, Kitchen, Bedroom, Bathroom, Office, and Guest Room
- **Quality Levels**: Basic, Standard, and Premium options
- **Location-Based Pricing**: Urban, Suburban, and Rural multipliers
- **Material Estimation**: Automatic calculation of required materials and costs
- **Cost Breakdown**: Detailed breakdown of room costs, labor costs, and base construction costs
- **Project Timeline**: Estimated project duration with phase-wise breakdown
- **Client Management**: Input and store client details
- **Data Persistence**: Save project summaries to file for future reference

## 🏗️ Project Structure

### Core Classes

1. **Config**: Static configuration class managing costs, labor rates, and multipliers
2. **InputValidator**: Validates and handles all user input with error checking
3. **Material**: Represents building materials with cost calculations
4. **Warehouse**: Estimates material requirements based on project size and quality
5. **Room**: Base class for different room types (Living Room, Kitchen, etc.)
6. **Construction**: Base class for construction types (House, Building)
7. **ProjectTimeline**: Manages project phases and timeline estimation
8. **RoomFactory**: Factory pattern implementation for creating room objects
9. **MenuSystem**: Handles user interface and menu navigation
10. **Client**: Manages client information and contact details

### Material Costs (per unit)
- Cement: $12.00 per bag
- Bricks: $0.60 per piece
- Paint: $6.00 per liter
- Steel: $8.00 per kg
- Wood: $15.00 per cubic meter
- Tiles: $25.00 per square meter

### Quality Multipliers
- Basic: 1.0x
- Standard: 1.3x
- Premium: 1.8x

### Location Multipliers
- Urban: 1.2x
- Suburban: 1.0x
- Rural: 0.9x

## 📦 System Requirements

- **Language**: C++ (C++11 or higher)
- **Compiler**: Any C++ compiler (g++, clang, MSVC, etc.)
- **OS**: Windows, macOS, or Linux
- **Dependencies**: None (uses only standard C++ libraries)

## ⚙️ Compilation Instructions

### On Windows (using MinGW or Visual Studio)

```bash
# Using g++ (MinGW)
g++ -o SmartBuilder "SMART BUILDER(C++).cpp"

# Using Visual Studio cl.exe
cl "SMART BUILDER(C++).cpp"
```

### On macOS/Linux

```bash
# Using g++
g++ -o SmartBuilder "SMART BUILDER(C++).cpp"

# Using clang
clang++ -o SmartBuilder "SMART BUILDER(C++).cpp"
```

## 🚀 How to Run

### Windows
```bash
SmartBuilder.exe
```

### macOS/Linux
```bash
./SmartBuilder
```

## 💻 Usage Guide

### Main Menu Options

1. **Start New Project** - Create a new construction project
2. **View Services** - Display available services and room types
3. **About Us** - Learn about the company
4. **Exit** - Close the application

### Creating a New Project

1. Select "Start New Project" from the main menu
2. Choose construction type: House or Building
3. Select quality level: Basic, Standard, or Premium
4. Choose location: Urban, Suburban, or Rural
5. Enter total construction area
6. Add rooms by selecting room type and specifying:
   - Room area (in square meters)
   - Number of windows
   - Number of doors
7. Review cost breakdown and project timeline
8. Confirm or decline the project

### Project Output

The system provides:
- **Material Estimates**: Quantities and costs for all materials
- **Cost Breakdown**: 
  - Room costs
  - Labor costs (based on construction type and size)
  - Base construction costs
  - Location-based adjustments
  - **Total estimated cost**
- **Project Timeline**: Duration of each phase and total project days
- **Property Features**: Specific features (for Houses: balcony, garden, garage; for Buildings: elevator, parking)

### Saved Data

Project details are automatically saved to `project_data.txt` including:
- Client information
- Construction details
- Material estimates
- Quality level
- Location
- Cost summary

## 📊 Example Workflow

```
1. Start application
2. Select "Start New Project"
3. Choose "House"
4. Select "Standard" quality
5. Choose "Urban" location
6. Enter area: 200 sq.m
7. Enter house details (floors, garage, etc.)
8. Add rooms: 3 Bedrooms, 1 Kitchen, 2 Bathrooms, 1 Living Room
9. Review calculated costs and timeline
10. Confirm project or modify and retry
```

## 🔢 Cost Calculation Formula

```
Total Cost = (Room Costs + Labor Costs + Base Costs) × Location Multiplier

Where:
- Room Costs = Sum of all room individual costs × Quality Multiplier
- Labor Costs = Area × Labor Rate × Quality Multiplier × Floor Adjustment
- Base Costs = Base cost per sq.m × Quality Multiplier + Feature Costs
```

## 📝 Notes

- All areas must be between minimum and maximum specified ranges
- Houses: 50-500 sq.m, Buildings: 100-1000 sq.m
- Room areas can be 5-100 sq.m
- Maximum 10 windows and 5 doors per room
- Total room area should not exceed 90% of total construction area
- Input validation prevents invalid data entry

## 🛠️ Development Notes

- **Object-Oriented Design**: Uses inheritance and polymorphism for extensibility
- **Memory Management**: Manual dynamic memory allocation with proper cleanup in destructors
- **Input Validation**: Comprehensive validation for all user inputs
- **Factory Pattern**: Used for creating different room types
- **Modular Architecture**: Easy to add new room types or features

## 📄 File Output

The application generates:
- `project_data.txt`: Contains all completed project proposals with client details and cost breakdowns

## 🎯 Future Enhancement Ideas

- Database integration for historical data
- Graphical user interface (GUI)
- Report generation in PDF format
- Image gallery for completed projects
- Customer reviews and ratings
- Multi-language support
- Mobile application companion

## 📞 Support

For bugs or feature requests, please review the code and contact the development team.

---
