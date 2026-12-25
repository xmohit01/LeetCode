class Solution {
public:
    vector<int> button;
    unordered_set<string> s;
    vector<vector<bool>> vis;
    void helper(int n, int presses) {

        // Convert button parity into a bitmask
        int mask = 0;

        for(int i = 0; i < 4; i++) {
            if(button[i]) mask |= (1 << i);
        }

        // Avoid visiting the same state again
        if(vis[mask][presses]) return;
        vis[mask][presses] = true;

        // All presses have been used, calculate the final bulb configuration
        if(presses <= 0) {
            int btn1 = button[0] % 2;
            int btn2 = button[1] % 2;
            int btn3 = button[2] % 2;
            int btn4 = button[3] % 2;

            string str = "";
            
            for(int i = 1; i <= n; i++) {
                int bulb = 1; // Initially all bulbs are ON

                // Button 1: Flips all bulbs
                if(btn1 % 2 != 0) bulb ^= 1;

                // Button 2: Flips even-positioned bulbs
                if((btn2 % 2 != 0) && i % 2 == 0) bulb ^= 1;

                // Button 3: Flips odd-positioned bulbs
                if((btn3 % 2 != 0) && i % 2 == 1) bulb ^= 1;

                // Button 4: Flips bulbs at positions 1, 4, 7, 10...
                if((btn4 % 2 != 0) && (i - 1) % 3 == 0) bulb ^= 1;

                // Add the current bulb state to the configuration
                str += (bulb + '0');
            }

            // Store the configuration in set
            s.insert(str);

            return;
        }

        // selecting button 1
        button[0]++;
        helper(n, presses - 1);
        button[0]--;

        // selecting button 2
        button[1]++;
        helper(n, presses - 1);
        button[1]--;

        // selecting button 3
        button[2]++;
        helper(n, presses - 1);
        button[2]--;

        // selecting button 4
        button[3]++;
        helper(n, presses - 1);
        button[3]--;


    }

    int flipLights(int n, int presses) {
        n = min(n, 6);
        presses = min(presses, 3);

        button.assign(4, 0);

        vis.assign(16, vector<bool>(presses + 1, false));

        helper(n, presses);

        return s.size();
    }
};