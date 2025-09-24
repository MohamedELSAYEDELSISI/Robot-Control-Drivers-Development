#include <ros.h>
#include <ros/time.h>
#include <sensor_msgs/Range.h>
#include <std_msgs/UInt32.h>
#include <std_msgs/Int32.h>
#include <std_msgs/String.h>
#include <Servo.h>


Servo f_servo;

#define trig 9
#define echo 8
#define TIME_INTERVAL 100
#define ENCODER_TIME_INTERVAL 40 

// Motor A connections
int enA = 6;
int in1 = 13;
int in2 = 12;
// Motor B connections
int enB = 5;
int in3 = 7;
int in4 = 10;

long currentMillis = 0 ; 
long previousMillis = 0 ;   
long E_currentMillis = 0 ; 
long E_previousMillis = 0 ;  

int distance=0,t=0;

const int maxRange = 400.0;   //Maximum range in centimeters
const int minRange = 2.0;     //Minimum range

unsigned long range_timer;    //Used to measure 50 ms interval

// instantiate node handle and publisher for 
//  a sensor_msgs/Range message (topic name is /ultrasound)
ros::NodeHandle  nh;
sensor_msgs::Range range_msg;
ros::Publisher pub_range( "ultrasonic", &range_msg);


std_msgs::Int32 left_distance;
ros::Publisher pub_left_distance("l_distance", &left_distance);

std_msgs::Int32 right_distance;
ros::Publisher pub_right_distance("r_distance", &right_distance);


char frameid[] = "/ultrasound";   // global frame id string

//encoder variables 
std_msgs::UInt32 left_ticks;
ros::Publisher pub_left_ticks("left_ticks", &left_ticks);

//encoder variables 
std_msgs::UInt32 right_ticks;
ros::Publisher pub_right_ticks("right_ticks", &right_ticks);


void cmdCallback(const std_msgs::String&str_msg_2 );
ros::Subscriber<std_msgs::String> sub("arduino_cmd", cmdCallback);


std_msgs::String str_msg;
ros::Publisher chatter("chatter", &str_msg);

float left_rpm = 0;
volatile int left_holes;

float right_rpm = 0;
volatile int right_holes;

void setup() 
{

  Serial.begin(9600);


  // Set all the motor control pins to outputs
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  // Turn off motors - Initial state
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);

  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);

  f_servo.attach(11);
  f_servo.write(90);

  
  nh.getHardware()->setBaud(9600);

 
  nh.initNode();
  nh.advertise(pub_range);
  nh.advertise(pub_left_ticks);
  nh.advertise(pub_right_ticks);
  nh.advertise(pub_left_distance);
  nh.advertise(pub_right_distance);
  nh.advertise(chatter);
  nh.subscribe(sub);

  
  // fill the description fields in the range_msg
  range_msg.radiation_type = sensor_msgs::Range::ULTRASOUND;
  range_msg.header.frame_id =  frameid;
  range_msg.field_of_view = 0.26;
  range_msg.min_range = minRange;
  range_msg.max_range = maxRange;


  //encoder interrupt 
  pinMode(2, INPUT);
  attachInterrupt(digitalPinToInterrupt(2), left_count, FALLING);
  pinMode(3, INPUT);
  attachInterrupt(digitalPinToInterrupt(3), right_count, FALLING);
}


void loop() 
{

   ultrasonic();
   ticks_publisher();
   nh.spinOnce();
}



void ultrasonic(){

  currentMillis = millis();


  if ((currentMillis - previousMillis) > TIME_INTERVAL){
  digitalWrite(trig,LOW);
  delayMicroseconds(5);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  t=pulseIn(echo,HIGH);
  range_msg.range =t/57;//Distance = (Speed of Sound * Time/2) = t/(1/((350*0.0001)/2))
  pub_range.publish(&range_msg);
  }
  }


int get_readings(){
  digitalWrite(trig,LOW);
  delayMicroseconds(5);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  t=pulseIn(echo,HIGH);
  int range =t/57;//Distance = (Speed of Sound * Time/2) = t/(1/((350*0.0001)/2))
  return range; 
  }

void ticks_publisher(){
  E_currentMillis = millis();
  
  if((E_currentMillis - E_previousMillis)> ENCODER_TIME_INTERVAL){
  left_ticks.data = left_holes;
  right_ticks.data = right_holes;
  pub_left_ticks.publish(&left_ticks);  
  pub_right_ticks.publish(&right_ticks);
  }
  
}

void left_count() {
  left_holes++;
  }

void right_count() {
  right_holes++;
}


void cmdCallback( const std_msgs::String& str_msg_2) {
  String cmd_str(str_msg_2.data); // convert const char* to String
  cmd_str.trim();
  //str_msg.data = cmd_str.c_str();
  //chatter.publish( &str_msg );
  // Move motors based on command
  
  if (cmd_str == "forward"){
    analogWrite(enA, 90);
    analogWrite(enB, 90);
    str_msg.data = str_msg_2.data;
    chatter.publish( &str_msg );
   digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  str_msg.data = "Done";
   chatter.publish(&str_msg);
  } 


   else if (cmd_str == "measure") {
    str_msg.data = str_msg_2.data;
    chatter.publish( &str_msg );
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    f_servo.write(180);
    delay(1500);
    left_distance.data = get_readings();
    pub_left_distance.publish(&left_distance);
    delay(500);
    f_servo.write(0);
    delay(1000);
    right_distance.data = get_readings();
    pub_right_distance.publish(&right_distance);
    delay(1500);
    f_servo.write(90);
    str_msg.data = "Done";
    chatter.publish(&str_msg);
  }
  
  else if (cmd_str == "back") {
    str_msg.data = str_msg_2.data;
    chatter.publish( &str_msg );
     digitalWrite(in1, LOW);
     digitalWrite(in2, HIGH);
     digitalWrite(in3, HIGH);
     digitalWrite(in4, LOW);
     //delay(1000);
     str_msg.data = "returned back";
     chatter.publish(&str_msg);
     
  }
   
  else if (cmd_str == "left") {
    str_msg.data = str_msg_2.data;
    chatter.publish( &str_msg );
   digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
    //delay(2000);
    str_msg.data = "Done";
    chatter.publish(&str_msg);
}

  else if (cmd_str == "right"){
  str_msg.data = str_msg_2.data;
  chatter.publish( &str_msg );
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  //delay(2000);
  str_msg.data = "Done";
    chatter.publish(&str_msg); 
  } 

  else if (cmd_str == "stop"){
  str_msg.data = str_msg_2.data;
  chatter.publish( &str_msg );
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    //delay(2000);
  str_msg.data = "Done";
    chatter.publish(&str_msg);
    
    }

  


   
}
