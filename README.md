# 🗳️ RMSTU Computer Club Election Management System

![C](https://img.shields.io/badge/language-C-blue.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)
![Status](https://img.shields.io/badge/Status-Active-brightgreen.svg)
![Platform](https://img.shields.io/badge/Platform-Console-lightgrey.svg)

A **fully functional election management system** written in **C**, built for the **Rangamati Science and Technology University (RMSTU) Computer Club**.  

This system enables administrators to **manage candidates, voters, and election processes** while ensuring **security, fairness, and transparency**. It is designed for batch-based student elections and supports multiple posts, including President, Vice Presidents, Secretaries, and Batch Executives.

---

## ✨ Key Highlights

- 🔐 **Admin-controlled election system** with secure login  
- 🗂️ **Data persistence** (all records stored in `data.txt`)  
- ⏳ **Time-restricted voting sessions** (3 minutes per voter)  
- 🎯 **Batch-based eligibility** for specific posts  
- 📊 **Transparent result display** with winner detection & tie handling  
- 🧑‍💻 **Lightweight console-based program** (runs on any OS with GCC)  

---

## 📌 Election Workflow

1. **Admin Login**  
   - Set up admin ID and password on the first run  
   - Register candidates and voters  
   - View voters/non-voters and display results  

2. **Voter Registration**  
   - Each voter is assigned a **unique ID (e.g., RMSTU01)**  
   - System generates a **random password** automatically  
   - Only batches **4 to 8** are eligible  

3. **Candidate Registration**  
   - Candidates must belong to eligible batches for specific posts  
   - Example: Only **Batch 4** can contest for **President**  

4. **Voting Process**  
   - Voter logs in using ID and password  
   - Allowed to vote only once for each eligible post  
   - A session lasts **3 minutes**; expired sessions are invalid  

5. **Result Calculation**  
   - Votes are tallied post-wise  
   - Winner or draw is declared automatically  
   - Final summary includes total votes and per-candidate counts  

---

## 🔑 Features in Detail

### 🛠 Admin Functionalities
- Change admin credentials securely  
- Register candidates with name, post, and batch  
- Register new voters and generate credentials  
- View list of all voters (with voting status)  
- Display non-voters for accountability  
- Show election results in tabular format  

### 🧑‍🎓 Voter Functionalities
- Secure login with **ID & password**  
- One-time voting per post  
- Session timer for fair voting  
- Batch-based post restrictions  

### 📊 Result Management
- Clear tabular result display  
- Winner announcement per post  
- Detects tie situations automatically  
- Shows total votes cast  

---

## ⚙️ Technologies Used

- **Language:** C  
- **Standard Libraries:**  
  - `<stdio.h>` → Input/Output handling  
  - `<stdlib.h>` → Memory allocation  
  - `<string.h>` → String operations  
  - `<time.h>` → Voting session timer  
  - `<stdbool.h>` → Boolean values  

---

## 🚀 Installation & Usage

1. **Clone this repository:**
   ```bash
   git clone https://github.com/your-username/rmstu-election-system.git
   cd rmstu-election-system
