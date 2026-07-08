/* ================================================================================
STANDARD PROPRIETARY END-USER LICENSE AGREEMENT (EULA)
================================================================================
LICENSE TYPE: CLOSED SOURCE - PROPRIETARY - NON-DISTRIBUTABLE
COPYRIGHT HOLDER: SHUBHAM ROY 
EFFECTIVE YEAR: 2026 ALL RIGHTS RESERVED

IMPORTANT-READ CAREFULLY: This End-User License Agreement ("EULA") is a legal 
agreement between you (either an individual or a single entity) and the Copyright 
Holder, SHUBHAM ROY, for the software product accompanying this EULA, which includes 
computer software, source code, binaries, object code, associated media, printed 
materials, and "online" or electronic documentation ("Software").

BY INITIALIZING, DOWNLOADING, COPYING, INSTALLING, OR OTHERWISE USING THE SOFTWARE, 
YOU AGREE TO BE BOUND BY THE TERMS OF THIS EULA. IF YOU DO NOT AGREE TO THE TERMS 
OF THIS EULA, DO NOT DOWNLOAD, INSTALL, COPY, OR USE THE SOFTWARE.

--------------------------------------------------------------------------------
1. INTELLECTUAL PROPERTY OWNERSHIP AND COPYRIGHT ASSERTION
--------------------------------------------------------------------------------
1.1 Ownership. The Software is protected by national copyright laws, international 
copyright treaties, and other intellectual property laws and treaties. The Software 
is licensed, not sold. All title, ownership rights, and intellectual property 
rights in and to the Software (including but not limited to any source code, 
algorithms, architecture, visual interfaces, graphics, animations, video, audio, 
music, text, and applets incorporated into the Software) are exclusively owned 
by the creator, SHUBHAM ROY.

1.2 Reservation of Rights. All rights not expressly granted to you under this EULA 
are strictly reserved by SHUBHAM ROY. No implied licenses are granted under any 
intellectual property rights.

--------------------------------------------------------------------------------
2. RESTRICTIONS ON USE, MODIFICATION, AND DISTRIBUTION
--------------------------------------------------------------------------------
2.1 No Copying or Duplication. You may not copy, duplicate, replicate, or 
reproduce the Software, source code, or documentation, in whole or in part, via 
any medium, electronic, mechanical, or otherwise, without the prior express 
written consensus of SHUBHAM ROY.

2.2 No Modification or Derivative Works. You shall not modify, adapt, alter, 
translate, or create derivative works based upon the Software or any portion of 
its source code. You shall not merge the Software into any other computer program 
or code structure.

2.3 Reverse Engineering Prohibited. You strictly agree not to decompile, 
disassemble, decrypt, extract, or reverse-engineer the source code, core algorithms, 
or underlying architecture of the Software, nor attempt to bypass any technological 
measures implemented to protect the code base.

2.4 No Distribution or Sublicensing. You are strictly prohibited from distributing, 
conveying, publishing, renting, leasing, lending, selling, sublicensing, assigning, 
or transferring the Software or your rights under this EULA to any third party under 
any circumstances. Any such unauthorized transfer shall be deemed null and void 
and constitutes an immediate material breach.

--------------------------------------------------------------------------------
3. CONFIDENTIALITY AND TRADE SECRETS
--------------------------------------------------------------------------------
3.1 Confidential Information. You acknowledge that the Software, including its 
source code structure, organization, layout, and logic, constitutes highly valuable 
confidential trade secrets belonging exclusively to SHUBHAM ROY. 

3.2 Non-Disclosure. You agree to maintain the absolute confidentiality of the 
source code and shall not disclose, expose, or demonstrate the code structure 
to any third party without explicit prior written authorization.

--------------------------------------------------------------------------------
4. TERMINATION OF AGREEMENT
--------------------------------------------------------------------------------
4.1 Automatic Termination. Without prejudice to any other rights, SHUBHAM ROY 
may terminate this EULA immediately and automatically if you fail to comply with 
any terms and conditions stated herein. 

4.2 Effect of Termination. Upon termination, you must immediately cease all use 
of the Software and permanently destroy all copies, binaries, and source files 
of the Software in your possession, custody, or control.

--------------------------------------------------------------------------------
5. ENFORCEMENT AND REMEDIES FOR INFRINGEMENT
--------------------------------------------------------------------------------
5.1 Legal Remedies. Any unauthorized copying, distribution, modification, or 
exposure of this source code will be prosecuted to the maximum extent permitted 
by law. SHUBHAM ROY reserves the right to seek emergency injunctive relief, 
statutory damages, legal fees, and civil or criminal penalties against any 
individual or entity found in violation of this copyright.

5.2 Jurisdiction. This Agreement shall be governed by, construed, and enforced 
in accordance with the substantive laws of India, including the Indian Copyright 
Act, 1957 (Sections 51, 63, and associated provisions), without regard to its 
conflict of laws principles.

--------------------------------------------------------------------------------
6. DISCLAIMER OF WARRANTY AND LIMITATION OF LIABILITY
--------------------------------------------------------------------------------
6.1 NO WARRANTY. THE SOFTWARE IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND, 
EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES 
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. THE ENTIRE RISK AS TO 
THE QUALITY AND PERFORMANCE OF THE SOFTWARE IS WITH YOU.

6.2 LIMITATION OF LIABILITY. IN NO EVENT SHALL THE COPYRIGHT HOLDER, SHUBHAM ROY, 
BE LIABLE FOR ANY CONSEQUENTIAL, INCIDENTAL, DIRECT, INDIRECT, SPECIAL, PUNITIVE, 
OR OTHER DAMAGES WHATSOEVER (INCLUDING, WITHOUT LIMITATION, DAMAGES FOR LOSS OF 
BUSINESS PROFITS, BUSINESS INTERRUPTION, LOSS OF BUSINESS INFORMATION, OR OTHER 
PECUNIARY LOSS) ARISING OUT OF THIS AGREEMENT OR THE USE OF OR INABILITY TO USE 
THE SOFTWARE.
================================================================================ */



#ifndef TURBOQUANT_HPP
#define TURBOQUANT_HPP

#include <vector>
#include <random>
#include <cmath>
#include <algorithm>

class TurboQuant {
public:
    int d; 
    std::vector<float> centroids;
    std::vector<float> rotation_matrix; // Pi Matrix
    std::vector<int8_t> qjl_signs;      // Stage 3 residuals

    TurboQuant(int dim, int b) : d(dim) {
        float scale = 1.0f / std::sqrt((float)d);
        // Step 1: Centroids (Lloyd-Max)
        if (b == 1) centroids = {-0.798f * scale, 0.798f * scale};
        else centroids = {-1.51f * scale, -0.453f * scale, 0.453f * scale, 1.51f * scale};

        // Step 2: Rotation Matrix Generation
        rotation_matrix.resize(d * d);
        std::mt19937 gen(42); 
        std::normal_distribution<float> dist(0.0f, scale);
        for (float& val : rotation_matrix) val = dist(gen);
    }

    // Stage 1 & 2: Rotate and Quantize (MSE)
    std::vector<int> compress_mse(const std::vector<float>& x) {
        std::vector<float> y = rotate(x);
        std::vector<int> indices(d);
        for (int i = 0; i < d; ++i) {
            indices[i] = find_nearest(y[i]);
        }
        return indices;
    }

    // Stage 3: Residuals with QJL (Algorithm 2)
    // Stage 3: Residuals with QJL in Rotated Space
    void apply_qjl_residual(const std::vector<float>& y, const std::vector<int>& indices) {
        qjl_signs.clear();
        for (int i = 0; i < d; ++i) {
            // y[i] original rotated value hai, centroids[indices[i]] uska quantized version
            float residual = y[i] - centroids[indices[i]];
            qjl_signs.push_back((residual >= 0) ? 1 : -1); 
        }
    }
    // TurboQuant class ke andar ye add karo:
    std::vector<float> decompress_with_qjl(const std::vector<int>& indices, float qjl_delta = 0.1f) {
        std::vector<float> reconstructed(d);
        for (int i = 0; i < d; ++i) {
            // Base quantization value
            float val = centroids[indices[i]];
            
            // Stage 3 Correction: Residual sign ko scale karke add karo
            // Delta (h) ek hyperparameter hai jo error ko minimize karta hai
            val += qjl_signs[i] * qjl_delta;
            
            reconstructed[i] = val;
        }
        return reconstructed;
    }

private:
    std::vector<float> rotate(const std::vector<float>& x) {
        std::vector<float> y(d, 0.0f);
        for (int i = 0; i < d; ++i) {
            for (int j = 0; j < d; ++j) {
                y[i] += rotation_matrix[i * d + j] * x[j];
            }
        }
        return y;
    }

    int find_nearest(float val) {
        int best_idx = 0;
        float min_dist = std::abs(val - centroids[0]);
        for (int i = 1; i < centroids.size(); ++i) {
            float dist = std::abs(val - centroids[i]);
            if (dist < min_dist) {
                min_dist = dist;
                best_idx = i;
            }
        }
        return best_idx;
    }
};

#endif