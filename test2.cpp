#include<bits/stdc++.h>

using namespace std;

class GymProfile{
    private:
    string memberName;
    string membershipTier;
    double bodyWeight;
    double benchPressMax;

    public:
    GymProfile(){
    string memberName="N/A";
    string membershipTier="N/A";
    double bodyWeight=0;
    double benchPressMax=0;
    }
    GymProfile(string name,string tier,double weight,double bench){
        setMemberName(name);
        setMembershipTier(tier);
        setBodyWeight(weight);
        setBenchPressMax(bench);
    }
    string getMemberName() const{
        return memberName;
    }
    string getMembershipTier() const{
        return membershipTier;
    }
    double getBodyWeight() const{
        return bodyWeight;
    }
    double getBenchPressMax() const{
        return benchPressMax;
    }
    void setMemberName(string name){
        memberName=name;
    }
    void setMembershipTier(string tier){
        if(tier.length()>3){
            membershipTier=tier;
        }
        else{
            membershipTier="Standard";
        }
    }
    void setBodyWeight(double weight){
        if(weight>=40 && weight<=200){
            bodyWeight=weight;
        }
        else{
            bodyWeight=70.0;
        }
    }
     void setBenchPressMax(double bench){
        benchPressMax=bench;
    }
   
};

    void completeTrainingSession(GymProfile &profile){
        double newBench=profile.getBenchPressMax()*1.05;
        double newWeight=profile.getBodyWeight()-1.5;
        profile.setBenchPressMax(newBench);
        profile.setBodyWeight(newWeight);
    }

int main()
{
    GymProfile player[3];
    player[0].setMemberName("Diana");
    player[0].setMembershipTier("Gold");
    player[0].setBenchPressMax(10);
    player[0].setBodyWeight(50);

    player[1].setMembershipTier("Silver");
    player[1].setMemberName("Dio");
    player[1].setBenchPressMax(14);
    player[1].setBodyWeight(245);

    player[2].setMemberName("Dick");
    player[2].setMembershipTier("old");
    player[2].setBenchPressMax(12);
    player[2].setBodyWeight(97);

   for(int i=0;i<3;i++){
    cout<<player[i].getMemberName()<<endl;
    cout<<player[i].getMembershipTier()<<endl;
    cout<<player[i].getBenchPressMax()<<endl;
    cout<<player[i].getBodyWeight()<<endl;
   }

   for(int i=0;i<3;i++){
     completeTrainingSession(player[i]);
   }
   
cout<<"==========================================="<<endl;
    for(int i=0;i<3;i++){
    cout<<player[i].getMemberName()<<endl;
    cout<<player[i].getMembershipTier()<<endl;
    cout<<player[i].getBenchPressMax()<<endl;
    cout<<player[i].getBodyWeight()<<endl;
   }
   return 0;
}